/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "blight.h"

#include "_logic.h"
#include "_map.h"
#include "_rect.h"
#include "_rules.h"
#include "_surface.h"
#include "_tactica.h"
#include "building.h"
#include "cell.h"
#include "detmath.h"
#include "globals.h"
#include "house.h"
#include "inline.h"
#include "logic.h"
#include "mouse.h"
#include "ovrlight.h"
#include "rules.h"
#include "savestream.h"
#include "sun.h"
#include "tactical.h"
#include "techno.h"
#include "wave.h"
#include "xsurface.h"

const char * LightBehaviorNames[LIGHT_BEHAVIOR_COUNT] =
{
	"None (Invisible)",
	"Sweep",
	"Circle",
	"Follow"
};


BuildingLightClass::BuildingLightClass(TechnoClass * owner) :
	BASECLASS(),
	Speed(0),
	RotationPivot(COORD_NONE),
	RotationTarget(COORD_NONE),
	Acceleration(0),
	IsOppositeDirection(false),
	Behavior(0),
	Target(NULL),
	Owner(owner)
{
	BuildingLights.Add(this);
	if (owner != NULL) {
		Init_Rotation_Arc(owner);

		Unlimbo(PositionCoord);
		Set_Behavior_Type(LIGHT_BEHAVIOR_SWEEP);
		IsOppositeDirection = BuildingLights.ID(this) % 2 != 0;
	}
}


BuildingLightClass::~BuildingLightClass(void)
{
	Limbo();
	BuildingLights.Delete(this);
}


void BuildingLightClass::Draw_It(Point2D const & point, Rect const & cliprect) const
{
	if (!Behavior || Owner == NULL || Owner->RTTI != RTTI_BUILDING) return;

	BuildingClass * building = (BuildingClass *)Owner;
	if (building == NULL || !building->IsActive || !building->Is_Powered_On() || building->IsFogged) return;

	if (Scen->Special.IsFogOfWar && Map.Is_Fogged(Get_Coord())) return;

	SpotLightClass * spotlight = new SpotLightClass(Get_Coord(), 16);

	int planar_dist = Distance(Owner->Center_Coord());
	int stage = Sweep_Stage();

	if (planar_dist > Rule->SpotlightLocationRadius && Behavior == LIGHT_BEHAVIOR_FOLLOW) {
		// A radius from 80 to 89 selects a circle of fixed size.
		int radius = stage + 80;
		radius &= (radius <= 0) - 1;
		if (radius >= 89) {
			radius = 89;
		}
		spotlight->Set_Radius(radius);
	} else {
		spotlight->Set_Radius(80);
	}

	spotlight->Draw_It();
	delete spotlight;

	// Draw the two edges of the beam.
	Coord here = PositionCoord;
	Coord there = Owner->Center_Coord();

	int distance = Distance(there);
	int detection = Detection_Radius();

	if (distance >= detection) {
		double angle = DetMath::asin((double)detection / (double)distance);

		Matrix3D mat;
		mat.Make_Identity();
		mat.Rotate_Z(angle);
		Vector3 v(here.X - there.X, here.Y - there.Y, here.Z - there.Z);
		Vector3 vec = mat * v;
		Coord arc1 = Coord(there.X + vec.X, there.Y + vec.Y, there.Z + vec.Z);

		mat.Make_Identity();
		mat.Rotate_Z(-angle);
		vec = mat * v;
		Coord arc2 = Coord(there.X + vec.X, there.Y + vec.Y, there.Z + vec.Z);

		Point2D arc1_px;
		Point2D arc2_px;
		Point2D caster_px;
		TacticalMap->Coord_To_Pixel(arc1, arc1_px);
		TacticalMap->Coord_To_Pixel(arc2, arc2_px);
		TacticalMap->Coord_To_Pixel(Coord(there.X, there.Y, there.Z + 430), caster_px);

		arc1_px += TacticalRect.TopLeft;
		arc2_px += TacticalRect.TopLeft;
		caster_px += TacticalRect.TopLeft;
		Point2D caster_px2 = caster_px;

		int zstart = -Tactical::Z_Lepton_To_Pixel(there.Z + 400);
		int zend = -Tactical::Z_Lepton_To_Pixel(PositionCoord.Z + 250);

		if (Clip_Line_To_Rect(caster_px, arc1_px, TacticalRect)) {
			LogicalSurface->Draw_Depth_Glow_Line(LogicalSurface->Get_Rect(), caster_px, arc1_px, 75 - 6 * stage, zstart, zend);
		}
		if (Clip_Line_To_Rect(caster_px2, arc2_px, TacticalRect)) {
			LogicalSurface->Draw_Depth_Glow_Line(LogicalSurface->Get_Rect(), caster_px2, arc2_px, 75 - 6 * stage, zstart, zend);
		}
	}
}


void BuildingLightClass::AI(void)
{
	if (Owner == NULL || !Owner->IsActive) {
		Delete_Me();
		return;
	}

	Coord coord = PositionCoord;
	switch (Behavior) {
		default:
			coord = PositionCoord;
			break;

		case LIGHT_BEHAVIOR_FOLLOW:
			if (Target != NULL && Target->IsActive && Target->Distance_To(Owner) < Rule->SpotlightMovementRadius) {
				coord = Lerp(PositionCoord, Target->PositionCoord, 0.25);
			} else {
				Set_Behavior_Type(LIGHT_BEHAVIOR_SWEEP);
			}
			break;

		case LIGHT_BEHAVIOR_CIRCLE: {
			Coord owner_coord = Owner->PositionCoord;
			Speed += Rule->SpotlightSpeed * 4;

			if (Speed > DEG_TO_RAD(360)) {
				Speed -= DEG_TO_RAD(360);
			}

			Matrix3D mtx;
			mtx.Make_Identity();
			mtx.Rotate_Z(Speed);

			Vector3 v(RotationTarget.X - owner_coord.X, RotationTarget.Y - owner_coord.Y, RotationTarget.Z - owner_coord.Z);
			Vector3 vec = mtx * v;
			coord = Coord(owner_coord.X + vec.X, owner_coord.Y + vec.Y, owner_coord.Z + vec.Z);
		}
		break;

		case LIGHT_BEHAVIOR_SWEEP: {
			Speed += Acceleration;
			if (IsOppositeDirection) {
				if (Speed > Rule->SpotlightAngle / 2) {
					Acceleration -= Rule->SpotlightAcceleration;
					if (Acceleration < 0) {
						Acceleration = 0;
						IsOppositeDirection = false;
					}
				} else if (Acceleration < Rule->SpotlightSpeed) {
					Acceleration += Rule->SpotlightAcceleration;
				}
			} else {
				if (Speed < Rule->SpotlightAngle / -2) {
					Acceleration += Rule->SpotlightAcceleration;
					if (Acceleration > 0.0) {
						Acceleration = 0.0;
						IsOppositeDirection = true;
					}
				} else if (-Rule->SpotlightSpeed < Acceleration) {
					Acceleration -= Rule->SpotlightAcceleration;
				}
			}

			Matrix3D mtx;
			mtx.Make_Identity();
			mtx.Rotate_Z(Speed);

			Vector3 v(RotationTarget.X - RotationPivot.X, RotationTarget.Y - RotationPivot.Y, RotationTarget.Z - RotationPivot.Z);
			Vector3 vec = mtx * v;
			coord = Coord(RotationPivot.X + vec.X, RotationPivot.Y + vec.Y, RotationPivot.Z + vec.Z);
		}
		break;
	}

	PositionCoord = coord;

	BuildingClass * owner_building = (Owner->RTTI == RTTI_BUILDING) ? (BuildingClass *)Owner : NULL;

	// Fire the triggers for enemies in the light.
	if (Behavior == LIGHT_BEHAVIOR_SWEEP) {
		if (owner_building != NULL && owner_building->IsActive && owner_building->Is_Powered_On() && owner_building->Tag != NULL) {
			bool found = false;
			Cell cell = PositionCell;
			int detection = Detection_Radius() + 30;
			HouseClass * house = Owner->House;

			for (int x = -1; x < 2; x++) {
				for (int y = -1; y < 2; y++) {
					ObjectClass * occupier = Map[cell + Cell(x, y)].Cell_Occupier();
					while (occupier != NULL) {
						if ((occupier->RTTI == RTTI_INFANTRY || occupier->RTTI == RTTI_UNIT) && !house->Is_Ally(occupier)) {
							int dist = occupier->Center_Coord().Distance_To(Get_Coord());
							if (dist < detection) {
								found = true;
							}
						}
						occupier = occupier->Next;
					}

				}
			}

			if (found) {
				owner_building->Tag->Spring(TEVENT_ENEMY_IN_SPOTLIGHT, owner_building);
				owner_building->Tag->Spring(TEVENT_ENEMY_IN_SPOTLIGHT_REPEATING, owner_building);
			}
		}
	}
}


ClassID BuildingLightClass::Class_ID(void) const
{
	return(ClassID_BuildingLightClass);
}


void BuildingLightClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Speed);
	stream.Serialize(RotationPivot);
	stream.Serialize(RotationTarget);
	stream.Serialize(Acceleration);
	stream.Serialize(IsOppositeDirection);
	stream.Serialize(Behavior);
	stream.Serialize(Target);
	stream.Serialize(Owner);
}


ObjectTypeClass const * BuildingLightClass::Class_Of(void) const
{
	return(NULL);
}


LayerType BuildingLightClass::In_Which_Layer(void) const
{
	return(LAYER_AIR);
}


void BuildingLightClass::Detach(AbstractClass const * target, bool all)
{
	BASECLASS::Detach(target, all);
	if (Target == target) {
		Target = NULL;
	}
	if (Owner == target) {
		Owner = NULL;
	}
}


void BuildingLightClass::Init_Rotation_Arc(TechnoClass * owner)
{
	Coord target = Move_Coord(owner->PositionCoord, owner->PrimaryFacing.Current(), Rule->SpotlightLocationRadius);
	RotationTarget = target;

	RotationPivot = Move_Coord(owner->PositionCoord, owner->PrimaryFacing.Current(), -Rule->SpotlightMovementRadius);

	PositionCoord = target;
}


/// <summary>
/// With LIGHT_BEHAVIOR_FOLLOW, the light follows the closest enemy next to it.
/// </summary>
void BuildingLightClass::Set_Behavior_Type(LightBehaviorType type)
{
	Behavior = type;
	Speed = 0;

	if (Behavior == LIGHT_BEHAVIOR_FOLLOW) {
		Cell cell = PositionCell;

		int mindist = 9999999;
		ObjectClass * closest = NULL;

		HouseClass * house = Owner->House;

		for (int x = -1; x < 2; x++) {
			for (int y = -1; y < 2; y++) {
				ObjectClass * occupier = Map[cell + Cell(x, y)].Cell_Occupier();
				while (occupier != NULL) {
					if ((occupier->RTTI == RTTI_INFANTRY || occupier->RTTI == RTTI_UNIT) && !house->Is_Ally(occupier)) {
						int dist = occupier->Center_Coord().Distance_To(Get_Coord());
						if (dist < mindist) {
							closest = occupier;
							mindist = dist;
						}
					}
					occupier = occupier->Next;
				}

			}
		}

		if (closest != NULL) {
			Target = (TechnoClass *)closest;
		}
	}
}


int BuildingLightClass::Detection_Radius(void) const
{
	// Don't write 112.0 / 15.0. That is slightly larger and changes the radius for some stages.
	static const double _scale = 7.466666666666666;
	int radius = Sweep_Stage() * _scale;
	radius += Rule->SpotlightRadius;
	return(radius);
}


/// <summary>
/// From 0 at SpotlightLocationRadius to 10 at SpotlightMovementRadius.
/// </summary>
int BuildingLightClass::Sweep_Stage(void) const
{
	int dist = Center_Coord().Distance_To(Owner->Center_Coord());
	int radius = Rule->SpotlightLocationRadius;
	if (dist < radius) {
		return(0);
	}
	return((dist - radius) / ((Rule->SpotlightMovementRadius - radius) / 10));
}


void BuildingLightClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(Speed);
	crc(RotationPivot.X);
	crc(RotationPivot.Y);
	crc(RotationPivot.Z);
	crc(RotationTarget.X);
	crc(RotationTarget.Y);
	crc(RotationTarget.Z);
	crc(Acceleration);
	crc(IsOppositeDirection);
	crc(Behavior);
	if (Target != NULL) {
		crc(Target->Fetch_ID());
	}
	if (Owner != NULL) {
		crc(Owner->Fetch_ID());
	}
}


bool BuildingLightClass::Limbo(void)
{
	if (BASECLASS::Limbo()) {
		Logic.Remove(this);
		return(true);
	}
	return(false);
}


bool BuildingLightClass::Unlimbo(Coord const & coord, Dir256 dir)
{
	if (BASECLASS::Unlimbo(coord, dir)) {
		Logic.Submit(this);
		return(true);
	}
	return(false);
}
