/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "tunnel.h"

#include "_map.h"
#include "_rules.h"
#include "_tactica.h"
#include "anim.h"
#include "cell.h"
#include "combat.h"
#include "coord.h"
#include "face.h"
#include "foot.h"
#include "globals.h"
#include "house.h"
#include "inline.h"
#include "map.h"
#include "rules.h"
#include "savestream.h"
#include "scenario.h"
#include "sun.h"
#include "tactical.h"

#include "layer.hh"
#include "visual.hh"


TunnelLocomotionClass::TunnelLocomotionClass(void) :
	BASECLASS(),
	State(STATE_IDLE),
	DestinationCoord(COORD_NONE),
	IsUnderground(false)
{
}


bool TunnelLocomotionClass::Is_Moving(void)
{
	if (State != STATE_IDLE) {
		return(true);
	}
	return(false);
}


bool TunnelLocomotionClass::Is_Moving_Now(void)
{
	if (Is_Moving() && State != STATE_TURNING) {
		return(true);
	}
	return(false);
}


Coord TunnelLocomotionClass::Destination(void)
{
	if (Is_Moving()) {
		return(DestinationCoord);
	}
	return(LinkedTo->PositionCoord);
}


void TunnelLocomotionClass::Move_To(Coord to)
{
	if (LinkedTo->StunDuration <= 0) {
		Coord coord = to;
		DestinationCoord = LinkedTo->Class_Of()->Coord_Fixup(to);
		if (coord != COORD_NONE && LinkedTo->HeightAGL < 0) {
			if (State != STATE_DESCENDING && State != STATE_ASCENDING && State != STATE_TURNING && State != STATE_EMERGING && State != STATE_DIGGING_IN) {
				LinkedTo->Mark(MARK_UP);
				State = STATE_TUNNELING;
				LinkedTo->Disable_Sensors();
			}
		}
		if (State == STATE_IDLE) {
			State = STATE_TURNING;
		}
	}
}


void TunnelLocomotionClass::Stop_Moving(void)
{
	switch (State) {
		case STATE_ABORTING:
			DestinationCoord = COORD_NONE;
			break;
		case STATE_EMERGING:
			DestinationCoord = COORD_NONE;
			break;
		case STATE_ASCENDING:
			DestinationCoord = COORD_NONE;
			break;

		case STATE_TURNING:
			DestinationCoord = COORD_NONE;
			break;

		case STATE_TUNNELING: {
			Coord pos = LinkedTo->PositionCoord;
			// Come up at the nearest free cell, unless the destination is less than a cell away.
			if (Point2D(pos - Point2D(DestinationCoord)).Length() > CELL_LEPTON_DIAG) {

				Cell cell = LinkedTo->PositionCell;
				Cell nearby = Map.Nearby_Location(cell, SPEED_TRACK, Map.Get_Cell_Zone(cell), MZONE_NORMAL, false, Point2D(1, 1), false, false, true);

				if (nearby == CELL_NONE) {
					nearby = Map.Nearby_Location(cell, SPEED_TRACK, -1, MZONE_NORMAL, false, Point2D(1, 1), false, false, true);
				}

				if (nearby == CELL_NONE) {
					LinkedTo->Take_Damage(LinkedTo->Strength, 0, Rule->C4Warhead, NULL, true, true);
					DestinationCoord = COORD_NONE;
				} else {
					DestinationCoord = nearby;
				}
			}
			break;
		}

		case STATE_DESCENDING:
			State = STATE_ASCENDING;
			DestinationCoord = COORD_NONE;
			break;

		case STATE_DIGGING_IN:
			State = STATE_ABORTING;
			DestinationCoord = COORD_NONE;
			break;
	}
}


bool TunnelLocomotionClass::Process(void)
{
	if (Is_Moving()) {
		int agl = LinkedTo->HeightAGL;
		int hgt = LinkedTo->Height;
		int lyr = In_Which_Layer();
		switch (State) {

			case STATE_TURNING:
				if (agl < 0) {
					State = STATE_DESCENDING;
				} else {
					Process_Turning();
				}
				break;

			case STATE_DIGGING_IN:
				if (agl < 0) {
					State = STATE_DESCENDING;
				} else {
					Process_Digging_In();
				}
				break;

			case STATE_DESCENDING:
				// This depth doesn't depend on the height of the ground.
				if (hgt == -CELL_LEPTON) {
					LinkedTo->Mark(MARK_UP);
					State = STATE_TUNNELING;
					LinkedTo->Disable_Sensors();
				} else {
					Process_Descending();
				}
				break;

			case STATE_TUNNELING:
				Process_Tunneling();
				break;

			case STATE_ASCENDING:
				Process_Ascending();
				break;

			case STATE_EMERGING:
				Process_Emerging();
				break;

			case STATE_ABORTING:
				Process_Aborting();
				break;
		}

		if (LinkedTo->IsSelected) {
			if (!LinkedTo->House->Is_Player_Control()) {
				if (Map.Is_Shrouded(LinkedTo->PositionCoord) || (Scen->Special.IsFogOfWar && Map.Is_Fogged(LinkedTo->PositionCoord))) {
					LinkedTo->Unselect();
				}
			}
		}
		LinkedTo->Remove_Damage_Particle();
		if (In_Which_Layer() != lyr) {
			Map.Submit(LinkedTo);
		}
		return(true);
	}

	return(false);
}


VisualType TunnelLocomotionClass::Visual_Character(bool flag)
{
	if (State == STATE_TUNNELING) {
		if (flag) {
			return(VISUAL_HIDDEN);
		}
		return(VISUAL_RIPPLE);
	}
	return(VISUAL_NORMAL);
}


void TunnelLocomotionClass::Process_Turning(void)
{
	if (!LinkedTo->PrimaryFacing.Is_Rotating()) {
		DirType dir = DirType().Direction(LinkedTo->PositionCoord, DestinationCoord);
		if (dir != LinkedTo->PrimaryFacing.Current()) {
			Do_Turn(dir);
		} else {
			// The frames for a turn of 90 degrees.
			DigTimer = ((64.0 / LinkedTo->TClass->ROT) / Rule->TunnelSpeed);
			State = STATE_DIGGING_IN;
			Sound_Effect(Rule->DigSound, LinkedTo->PositionCoord);
			if (Rule->Dig != NULL) {
				new AnimClass(Rule->Dig, LinkedTo->PositionCoord);
			}
			IsUnderground = false;
		}
	}
}


void TunnelLocomotionClass::Process_Digging_In(void)
{
	if (DigTimer.Progress() >= 1.0) {
		LinkedTo->Set_Speed(1.0);
		State = STATE_DESCENDING;
		Sound_Effect(Rule->DigSound, LinkedTo->PositionCoord);
		if (Rule->Dig != NULL) {
			new AnimClass(Rule->Dig, LinkedTo->PositionCoord);
		}
		// Enemies lose the unit as a target, unless they can sense it.
		LinkedTo->Detach_All(false);
	}
}


void TunnelLocomotionClass::Process_Aborting(void)
{
	if (DigTimer.Progress() >= 1.0) {
		State = STATE_IDLE;
		LinkedTo->NavCom = NULL;
	}
}


void TunnelLocomotionClass::Process_Descending(void)
{
	Coord coord = LinkedTo->PositionCoord;

	int mheight = -CELL_LEPTON;

	if (coord.Z > mheight) {

		int speed = int(LinkedTo->Current_Speed() * Rule->TunnelSpeed);
		if (speed <= 5) {
			speed = 5;
		}
		coord.Z -= speed;
		if (coord.Z < mheight) {
			coord.Z = mheight;
		}
		LinkedTo->PositionCoord = coord;

	} else {
		LinkedTo->Mark(MARK_UP);
		State = STATE_TUNNELING;
		LinkedTo->Disable_Sensors();
	}
}


void TunnelLocomotionClass::Process_Tunneling(void)
{
	Coord coord = LinkedTo->PositionCoord;

	// Closer than 20 leptons counts as arrived.
	if (Point2D(DestinationCoord).Distance_To(coord) < 20) {

		coord = DestinationCoord;
		coord.Z = -CELL_LEPTON;

		// If the cell is blocked, go on to a free one nearby.
		if (LinkedTo->Can_Enter_Cell(&Map[(Coord const &)(LinkedTo->PositionCoord)]) && Map.In_Local_Radar(LinkedTo->PositionCoord)) {

			Cell cell = LinkedTo->PositionCell;
			cell = Map.Nearby_Location(cell, SPEED_TRACK, Map.Get_Cell_Zone(cell), MZONE_NORMAL, false, Point2D(1, 1), false, false, true);

			if (cell == CELL_NONE) {
				cell = Map.Nearby_Location(LinkedTo->PositionCell, SPEED_TRACK, -1, MZONE_SUBTERANNEAN, false, Point2D(1, 1), false, false, true);
			}

			if (cell == CELL_NONE) {
				LinkedTo->Take_Damage(LinkedTo->Strength, 0, Rule->C4Warhead, NULL, true, true);
				return;
			}

			Move_To(Coord(cell, 0));

		} else {
			if (LinkedTo->HeightAGL > -50) {
				Sound_Effect(Rule->DigSound, LinkedTo->PositionCoord);
			}
			State = STATE_ASCENDING;
			LinkedTo->Mark(MARK_DOWN);
			LinkedTo->Enable_Sensors();
			IsUnderground = false;
		}

	} else {
		// Underground, all units move 19 leptons per frame.
		coord = Move_Coord(coord, DirType().Direction(coord, DestinationCoord), 19);
	}

	LinkedTo->PositionCoord = coord;
}


void TunnelLocomotionClass::Process_Ascending(void)
{
	Coord coord = LinkedTo->PositionCoord;

	int mheight = Map.Get_Height_GL(coord);

	if (coord.Z < mheight) {
		int height = LinkedTo->HeightAGL;

		int speed = int(LinkedTo->Current_Speed() * Rule->TunnelSpeed);
		if (speed <= 5) {
			speed = 5;
		}
		coord.Z += speed;
		if (coord.Z > mheight) {
			coord.Z = mheight;
		}
		LinkedTo->PositionCoord = coord;

		// Start the effects 50 leptons below the ground.
		if (height <= -50 && LinkedTo->HeightAGL > -50) {
			Sound_Effect(Rule->DigSound, LinkedTo->PositionCoord);
			if (Rule->Dig != NULL) {
				new AnimClass(Rule->Dig, LinkedTo->PositionCoord);
			}
		}
	} else {
		LinkedTo->Look();
		DigTimer = int(64.0 / LinkedTo->TClass->ROT);
		LinkedTo->Set_Speed(0);
		State = STATE_EMERGING;
	}
}


void TunnelLocomotionClass::Process_Emerging(void)
{
	if (DigTimer.Progress() >= 1.0) {
		LinkedTo->Per_Cell_Process(PCP_END);
		if (LinkedTo != NULL && LinkedTo->IsActive && !LinkedTo->IsInLimbo && !LinkedTo->IsFalling) {
			Stop_Moving();
			State = STATE_IDLE;
			LinkedTo->NavCom = NULL;
		}
	}
}


Matrix3D TunnelLocomotionClass::Draw_Matrix(int * key)
{
	if (State == STATE_IDLE) {
		int ramp = Map[(Coord const &)(LinkedTo->PositionCoord)].Ramp;
		Matrix3D mtx;
		if (key != NULL && *key != -1) {
			*key = ramp + (*key << 6);
		}
		mtx.Make_Identity();
		if (ramp != 0) {
			mtx = Get_Slope_Matrix(ramp) * BASECLASS::Draw_Matrix(key);
		} else {
			mtx = BASECLASS::Draw_Matrix(key);
		}
		return(mtx);
	}
	if (key != NULL) {
		*key = -1;
	}
	double theta;

	switch (State) {

		case STATE_DESCENDING:
			theta = DEG_TO_RAD(90);
			break;

		case STATE_ASCENDING:
			theta = DEG_TO_RAD(-90);
			break;

		case STATE_DIGGING_IN:
			if (key != NULL) {
				*key = -1;
			}
			theta = DigTimer.Progress() * DEG_TO_RAD(90);
			break;

		case STATE_EMERGING:
			if (key != NULL) {
				*key = -1;
			}
			theta = (1.0 - DigTimer.Progress()) * -DEG_TO_RAD(90);
			break;

		case STATE_ABORTING:
			if (key != NULL) {
				*key = -1;
			}
			theta = (1.0 - DigTimer.Progress()) * DEG_TO_RAD(90);
			break;

		default:
			theta = 0.0;
			break;
	}
	Matrix3D mtx = BASECLASS::Draw_Matrix(key);
	if (key != NULL && *key != -1) {
		*key = *key << 8;
		*key |= (int(theta * 32.0) & 64-1);
	}
	mtx.Rotate_Y(theta);
	return(mtx);
}


int TunnelLocomotionClass::Z_Adjust(void)
{
	static int tunnel_Z_Adjust[] = {45, 45};

	Coord coord = LinkedTo->PositionCoord;
	Point2D point1;
	TacticalMap->Coord_To_Pixel(coord, point1);

	coord.Z = Map.Get_Height_GL(coord);

	Point2D point2;
	TacticalMap->Coord_To_Pixel(coord, point2);

	int zadjust = point1.Y - point2.Y;

	double progress = DigTimer.Progress();

	Dir256 face = LinkedTo->PrimaryFacing.Current().As_Dir256();

	switch (State) {

		case STATE_TUNNELING:
			return(tunnel_Z_Adjust[1] + zadjust);

		case STATE_EMERGING:
			return(tunnel_Z_Adjust[0] * (1.0 - progress) + zadjust);

		case STATE_DIGGING_IN:
			if (progress > 0.4 && !IsUnderground) {
				IsUnderground = true;
			}
			if (face > Dir256(70) && face < Dir256(140)) {
				zadjust = tunnel_Z_Adjust[1] + zadjust;
			} else {
				zadjust = tunnel_Z_Adjust[1] * progress + zadjust;
			}
			return(zadjust);

		case STATE_DESCENDING:
			return(tunnel_Z_Adjust[1] + zadjust);

		case STATE_ASCENDING:
			return(tunnel_Z_Adjust[0] + zadjust);
	}

	return(BASECLASS::Z_Adjust());
}


ZGradientType TunnelLocomotionClass::Z_Gradient(void)
{
	if (State == STATE_DESCENDING || State == STATE_DIGGING_IN || State == STATE_ABORTING || State == STATE_EMERGING || State == STATE_ASCENDING) {
		return(ZGRAD_90DEG);
	}
	return(BASECLASS::Z_Gradient());
}


bool TunnelLocomotionClass::Is_To_Have_Shadow(void)
{
	if (State == STATE_IDLE || State == STATE_TURNING || State == STATE_ABORTING || State == STATE_DIGGING_IN || State == STATE_EMERGING) {
		return(true);
	}
	return(false);
}


MoveType TunnelLocomotionClass::Can_Enter_Cell(Cell cell)
{
	if (!Debug_Map && !Map[cell].Can_Burrow_Here()) {
		return(MOVE_NO);
	}
	return(MOVE_OK);
}


void TunnelLocomotionClass::Do_Turn(DirType coord)
{
	DirType dir = coord;
	LinkedTo->PrimaryFacing.Set_Desired(dir);
}


ClassID TunnelLocomotionClass::Class_ID(void) const
{
	return(ClassID_TunnelLocomotion);
}


void TunnelLocomotionClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(State);
	stream.Serialize(DestinationCoord);
	stream.Serialize(DigTimer);
	stream.Serialize(IsUnderground);
}


LayerType TunnelLocomotionClass::In_Which_Layer(void)
{
	if (State != STATE_TUNNELING) {
		return(LAYER_GROUND);
	}
	return(LAYER_UNDERGROUND);
}


FireErrorType TunnelLocomotionClass::Can_Fire(void)
{
	FireErrorType fire = BASECLASS::Can_Fire();

	if (fire == FIRE_OK && State != STATE_IDLE) {
		fire = FIRE_MOVING;
	}

	return(fire);
}


bool TunnelLocomotionClass::Is_Surfacing(void)
{
	return(State == STATE_ASCENDING || State == STATE_EMERGING);
}
