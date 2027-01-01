/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "droppod.h"

#include "_map.h"
#include "_rand.h"
#include "_rules.h"
#include "anim.h"
#include "cell.h"
#include "combat.h"
#include "coord.h"
#include "detmath.h"
#include "foot.h"
#include "globals.h"
#include "house.h"
#include "map.h"
#include "rules.h"
#include "saveload.h"
#include "savestream.h"
#include "sun.h"
#include "weapon.h"

#include "layer.hh"


DropPodLocomotionClass::DropPodLocomotionClass(void) :
	BASECLASS(),
	Direction(DPOD_DIR_NE),
	DestinationCoord(COORD_NONE)
{
}


DropPodLocomotionClass::~DropPodLocomotionClass(void)
{
}


bool DropPodLocomotionClass::Is_Moving(void)
{
	return(true);	// The unit gets its previous locomotor back when it lands.
}


Coord DropPodLocomotionClass::Destination(void)
{
	return(DestinationCoord);
}


bool DropPodLocomotionClass::Process(void)
{
	// Keeps this locomotor alive until the function returns, because the unit gets its previous one
	// back.
	std::unique_ptr<ILocomotion> self;

	Coord coord = LinkedTo->PositionCoord;
	Coord smoke_coord = coord;

	// Fall faster the higher it is.
	int speed = LinkedTo->HeightAGL / 10 + 2;
	if (Rule->DropPodSpeed > speed) {
		speed = Rule->DropPodSpeed;
	}

	double horspeed = DetMath::cos(Rule->DropPodAngle) * speed;

	switch (Direction) {
		case DPOD_DIR_NE:
		default:
			coord.X -= horspeed;
			break;
		case DPOD_DIR_NW:
			coord.X += horspeed;
			break;
		case DPOD_DIR_SE:
			coord.Y -= horspeed;
			break;
		case DPOD_DIR_SW:
			coord.Y += horspeed;
			break;
	}

	coord.Z -= DetMath::sin(Rule->DropPodAngle) * speed;

	int height = LinkedTo->HeightAGL;
	FootClass * linked = LinkedTo;

	if (height <= 0) {
		linked->HeightAGL = 0;
		coord = linked->PositionCoord;
		linked->Limbo();

		std::unique_ptr<ILocomotion> carried = End_Piggyback();
		if (carried != nullptr) {
			self = std::move(LinkedTo->Locomotion);
			LinkedTo->Locomotion = std::move(carried);
		}

		// If the cell is blocked, the drop pod explodes with its passenger.
		if (!linked->Unlimbo(coord, DIR_N)) {
			Explosion_Damage(coord, 100, LinkedTo, Rule->C4Warhead);
			AnimTypeClass const * anim = Combat_Anim(100, Rule->C4Warhead, LAND_CLEAR, coord);
			if (anim != NULL) {
				new AnimClass(anim, coord, 0, 1, ShapeFlags_Type(SHAPE_CENTER | SHAPE_WIN_REL | SHAPE_ZGRAD), Get_Explosion_Z(coord));
			}
			linked->Count_Loss();
			linked->Delete_Me();
		} else {
			if (Rule->DropPod.Count() > 0) {
				new AnimClass(Rule->DropPod[Direction % Rule->DropPod.Count()], coord);
			}
			linked->Mark(MARK_DOWN);
			linked->HeightAGL = 0;
			// On a slope, a jumpjet was still above the ground.
			if (linked->In_Which_Layer() != linked->Layer) {
				Map.Submit(linked);
			}
			linked->Enter_Idle_Mode();
			linked->Commence();
			linked->Scatter(COORD_NONE);
		}
	} else {
		LinkedTo->PositionCoord = coord;
		WeaponTypeClass const * weapon = Rule->DropPodWeapon;

		if (weapon != NULL) {
			if (Frame % 6 == 0) {
				AnimType type = AnimTypeClass::From_Name("SMOKEY");
				if (type != ANIM_NONE) {
					new AnimClass(AnimTypes[type], smoke_coord);
				}
			}
			// Fire at the landing place, unless a friendly object is there.
			if (Frame % 3 == 0) {
				if (!LinkedTo->House->Is_Ally(Map[DestinationCoord].Cell_Techno())) {
					Coord scattered_coord = Coord_Scatter(DestinationCoord, CELL_LEPTON / 3, false);
					Sound_Effect((VocType)weapon->Sound.Pick(NonCriticalRandomNumber), coord);
					Explosion_Damage(scattered_coord, 2 * weapon->Attack, LinkedTo, weapon->WarheadPtr);
					AnimTypeClass const * anim = Combat_Anim(2 * weapon->Attack, weapon->WarheadPtr, LAND_CLEAR, scattered_coord);
					if (anim != NULL) {
						new AnimClass(anim, scattered_coord, 0, 1, ShapeFlags_Type(SHAPE_CENTER | SHAPE_WIN_REL | SHAPE_ZGRAD), Get_Explosion_Z(scattered_coord));
					}
				}
			}
		}
	}
	return(true);
}


/// <summary>
/// Puts the unit on the map, high above the destination. The destination can't be changed
/// afterward.
/// </summary>
void DropPodLocomotionClass::Move_To(Coord to)
{
	if (DestinationCoord == COORD_NONE) {

		DestinationCoord = to;
		DestinationCoord.Z = Map.Get_Height_GL(DestinationCoord);

		Coord dropcoord = DestinationCoord;
		dropcoord.Z += Rule->DropPodHeight;
		double dropradius = (double)Rule->DropPodHeight / DetMath::tan(Rule->DropPodAngle);
		dropcoord.X += dropradius;

		CellClass * cptr = &Map[dropcoord];

		// Come from a side where the start is still on the map.
		if (Map.In_Local_Radar(dropcoord)) {
			Direction = DPOD_DIR_NE;
		} else {
			dropcoord.X = DestinationCoord.X - dropradius;
			cptr = &Map[dropcoord];

			if (Map.In_Local_Radar(dropcoord)) {
				Direction = DPOD_DIR_NW;
			} else {
				dropcoord.X = DestinationCoord.X;
				dropcoord.Y = DestinationCoord.Y + dropradius;
				cptr = &Map[dropcoord];

				if (Map.In_Local_Radar(dropcoord)) {
					Direction = DPOD_DIR_SE;
				} else {
					dropcoord.Y = DestinationCoord.Y - dropradius;
					cptr = &Map[dropcoord];
					Direction = DPOD_DIR_SW;
				}
			}
		}

		LinkedTo->PositionCoord = dropcoord;

		if (LinkedTo->Unlimbo(dropcoord, DIR_S)) {
			LinkedTo->PositionCoord = dropcoord;
			LinkedTo->PrimaryFacing.Set(DIR_S << 8);
			if (Rule->AtmosphereEntry != NULL) {
				new AnimClass(Rule->AtmosphereEntry, dropcoord);
			}
		} else {
			LinkedTo->Unlimbo(dropcoord, DIR_S);
		}
	}
}


ClassID DropPodLocomotionClass::Class_ID(void) const
{
	return(ClassID_BallisticLocomotion);
}


void DropPodLocomotionClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Direction);
	stream.Serialize(DestinationCoord);

	bool haspiggy = (Piggybacker != NULL);
	stream.Serialize(haspiggy);

	if (haspiggy) {
		if (stream.Is_Saving()) {
			Save_Object(stream, Piggybacker.get());
		} else {
			Piggybacker = Load_Locomotor(stream);
		}
	}
}


void DropPodLocomotionClass::Stop_Moving(void)
{
	// empty
}


bool DropPodLocomotionClass::Begin_Piggyback(std::unique_ptr<ILocomotion> & carried)
{
	if (carried == nullptr || Piggybacker != nullptr) {
		return(false);
	}
	Piggybacker = std::move(carried);
	return(true);
}


std::unique_ptr<ILocomotion> DropPodLocomotionClass::End_Piggyback(void)
{
	return(std::move(Piggybacker));
}


bool DropPodLocomotionClass::Is_Ok_To_End(void)
{
	if (!Is_Moving() && Piggybacker != NULL) {
		return(true);
	}
	return(false);
}


LayerType DropPodLocomotionClass::In_Which_Layer(void)
{
	return(LAYER_AIR);
}


int DropPodLocomotionClass::Drawing_Code(void)
{
	return((unsigned)Direction % 2);
}
