/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "levitate.h"

#include "_map.h"
#include "_rules.h"
#include "anim.h"
#include "cell.h"
#include "detmath.h"
#include "foot.h"
#include "inline.h"
#include "mouse.h"
#include "particle.h"
#include "partsys.h"
#include "psystype.h"
#include "rules.h"
#include "savestream.h"

#include "layer.hh"


LevitateLocomotionClass::GlobalControlsStruct LevitateLocomotionClass::GlobalControls = {
	0.05,	// Drag
	4.0,	// MaxVelocityWhenHappy
	5.0,	// MaxVelocityWhenFollowing
	6.5,	// MaxVelocityWhenPissedOff
	0.01,	// AccelerationProbability
	20,		// AccelerationDuration
	0.5,	// Acceleration
	1.5,	// InitialBoost
	4,		// MaxBlockCount
	0.15,	// IntentionalDeacceleration
	0.3,	// IntentionalDriftVelocity
	1.5,	// ProximityDistance
};

TypeList<int> LevitateLocomotionClass::PropulsionSoundEffects;
int PropulsionSoundEffectIndex;

char const * LevitateLocomotionClass::INI_NAME = "LEVITATION";


LevitateLocomotionClass::LevitateLocomotionClass(void) :
	BASECLASS(),
	State(STATE_IDLE),
	Speed(0),
	MoveX(0),
	MoveY(0),
	AccelerationX(0),
	AccelerationY(0),
	AccelerationsRemaining(0),
	BlockTriesRemaining(4),
	MoveRate(0),
	Dampen(0)
{

}


void LevitateLocomotionClass::Link_To_Object(void *pointer)
{
	BASECLASS::Link_To_Object(pointer);
}


LevitateLocomotionClass::~LevitateLocomotionClass(void)
{

}


void LevitateLocomotionClass::Hover_AI(void)
{
	int height = LinkedTo->HeightAGL;
	int target_height = height;

	// Rise early if the next cell is higher.
	if (LinkedTo->Path[0] != FACING_NONE) {
		int here_terrain = Map.Get_Height_GL(LinkedTo->PositionCoord);
		if (Map.Get_Height_GL(Adjacent_Cell(LinkedTo->PositionCoord, (FacingType)LinkedTo->Path[0])) > here_terrain) {
			target_height = height - Rule->HoverHeight;
		}
	}

	height = (int)((double)height + Dampen);

	int id = LinkedTo->Fetch_ID();
	double bob_scale;
	if ((id & 1) != 0) {
		bob_scale = 1.0;
	} else {
		bob_scale = 1.1;
	}

	double bob = DetMath::sinf((double)((Frame + 2 * id) % (int)(bob_scale * Rule->HoverBob * TICKS_PER_MINUTE)) * DEG_TO_RAD(360) / (bob_scale * Rule->HoverBob * TICKS_PER_MINUTE));
	int final_height = (int)(bob + bob + (double)height);
	if (final_height < 0) {
		Dampen = 0;
		final_height = 0;
	}

	bool was_down = LinkedTo->IsDown;
	LinkedTo->IsDown = false;
	LinkedTo->Set_Height_AGL(final_height);
	LinkedTo->IsDown = was_down;

	if (target_height < Rule->HoverHeight) {
		if (BASECLASS::Is_Powered()) {
			Dampen = ((double)Rule->HoverHeight + (double)Rule->HoverHeight - (double)target_height) / (double)Rule->HoverHeight * (double)Rule->Gravity + Dampen;
		}
		if (target_height < Rule->HoverHeight / 4) {
			Dampen = (double)(Rule->Gravity / 3) + Dampen;
		}
	}

	Dampen = Dampen - (double)Rule->Gravity;
	Dampen = Dampen * Rule->HoverDampen;
}


void LevitateLocomotionClass::State_AI(void)
{
	switch (State) {
		case STATE_IDLE:
			Process_Idle();
			break;
		case STATE_ACCELERATING:
			Process_Accelerating();
			break;
		case STATE_CRUISING:
			Process_Cruising();
			break;
		case STATE_DECELERATING:
			Process_Decelerating();
			break;
		case STATE_DRIFTING:
			Process_Drifting();
			break;
		case STATE_ARRIVED:
			Process_Arrived();
			break;
		case STATE_RECENTERING:
			Process_Recentering();
			break;
		case STATE_DEPARTING:
			Process_Departing();
			break;
	}
}


void LevitateLocomotionClass::Process_Idle(void)
{
	if (Validate_TarCom()) {
		Steer_Towards(LinkedTo->TarCom->Center_Coord());
	} else if (Validate_NavCom()) {
		Steer_Towards(LinkedTo->NavCom->Center_Coord());
	} else {
		if (LinkedTo->Mission != MISSION_STICKY) {
			if (LinkedTo->Mission != MISSION_SLEEP) {
				// Start in a random direction now and then.
				if (Random_Double(0.0, 1.0) < GlobalControls.AccelerationProbability) {
					double angle = DEG_TO_RAD(360) * (Random_Double(0.0, 1.0));
					Accelerate(angle);
				}
			}
		}
	}

	if (State != STATE_IDLE) {
		if (LinkedTo->IsOccupyingCell) {
			LinkedTo->IsOccupyingCell = false;
			LinkedTo->Clear_Occupy_Bit(LinkedTo->PositionCoord);
		}
	}
}


void LevitateLocomotionClass::Process_Accelerating(void)
{
	if (Validate_TarCom() && Is_In_Proximity(LinkedTo->TarCom->Center_Coord())) {
		Decelerate();
	} else if (Validate_NavCom() && Is_In_Proximity(LinkedTo->NavCom->Center_Coord())) {
		AccelerationsRemaining = 0;
		State = STATE_DECELERATING;
		MoveRate = GlobalControls.IntentionalDeacceleration;
	} else if (AccelerationsRemaining == 0) {
		MoveRate = GlobalControls.Drag;
		State = STATE_CRUISING;
	}
}


void LevitateLocomotionClass::Process_Cruising(void)
{
	if (Validate_TarCom()) {
		// Too slow again. Brake to a stop, then thrust toward the target once more.
		if (Speed < GlobalControls.MaxVelocityWhenPissedOff || Is_In_Proximity(LinkedTo->TarCom->Center_Coord())) {
			Decelerate();
		}
	} else if (Validate_NavCom()) {
		if (Speed < GlobalControls.MaxVelocityWhenFollowing || Is_In_Proximity(LinkedTo->NavCom->Center_Coord())) {
			Decelerate();
		}
	} else {
		if (Speed < 0.01) {
			MoveRate = GlobalControls.Drag;
			State = STATE_IDLE;
			MoveY = 0;
			MoveX = 0;
			if (!LinkedTo->IsOccupyingCell) {
				LinkedTo->IsOccupyingCell = true;
				LinkedTo->Set_Occupy_Bit(LinkedTo->PositionCoord);
			}
		} else {
			if (AccelerationsRemaining == 0) {
				if (Speed < GlobalControls.MaxVelocityWhenHappy) {
					if (Random_Double(0.0, 1.0) < GlobalControls.AccelerationProbability) {
						double angle = DEG_TO_RAD(360) * (Random_Double(0.0, 1.0));
						Accelerate(angle);
					}
				}
			}
		}
	}

}


void LevitateLocomotionClass::Process_Decelerating(void)
{
	if (Speed < 0.01) {
		if (Validate_TarCom()) {
			Steer_Towards(LinkedTo->TarCom->Center_Coord());
		} else if (Validate_NavCom()) {
			Steer_Towards(LinkedTo->NavCom->Center_Coord());
		} else {
			MoveRate = GlobalControls.Drag;
			State = STATE_IDLE;
			MoveY = 0;
			MoveX = 0;
			if (!LinkedTo->IsOccupyingCell) {
				LinkedTo->IsOccupyingCell = true;
				LinkedTo->Set_Occupy_Bit(LinkedTo->PositionCoord);
			}
		}
	}
}


void LevitateLocomotionClass::Process_Drifting(void)
{
	if (Validate_TarCom()) {
		Steer_Towards(LinkedTo->TarCom->Center_Coord());
	} else if (Validate_NavCom()) {
		Steer_Towards(LinkedTo->NavCom->Center_Coord());
	} else {
		MoveRate = GlobalControls.Drag;
		State = STATE_CRUISING;
	}
}


void LevitateLocomotionClass::Process_Arrived(void)
{
	if (Validate_TarCom()) {
		Steer_Towards(LinkedTo->TarCom->Center_Coord());
	} else if (Validate_NavCom()) {
		if (Has_Arrived(LinkedTo->NavCom->Center_Coord())) {
			if (!LinkedTo->NavCom->Is_Techno()) {
				LinkedTo->NavCom = NULL;
			}
		} else {
			Steer_Towards(LinkedTo->NavCom->Center_Coord());
		}
	} else {
		MoveRate = GlobalControls.Drag;
		State = STATE_IDLE;
		MoveY = 0;
		MoveX = 0;
		if (!LinkedTo->IsOccupyingCell) {
			LinkedTo->IsOccupyingCell = true;
			LinkedTo->Set_Occupy_Bit(LinkedTo->PositionCoord);
		}
	}
}


void LevitateLocomotionClass::Process_Recentering(void)
{
	Coord home = Coord_Snap(LinkedTo->PositionCoord);

	Point2D pt(home.X, home.Y);
	Point2D p(LinkedTo->Center_Coord());
	if (pt.Distance_To(p) < 5) {
		Coord center;
		if (Validate_TarCom()) {
			center = LinkedTo->TarCom->Center_Coord();
		} else if (Validate_NavCom()) {
			center = LinkedTo->NavCom->Center_Coord();
		} else {
			MoveRate = GlobalControls.Drag;
			State = STATE_CRUISING;
			return;
		}

		// Only the first step of the path is used.
		LinkedTo->Basic_Path(center.As_Cell(), 0, 0);
		Set_Coord(home);

		DirType dir;
		if (LinkedTo->Path[0] == FACING_NONE) {
			dir = Direction(LinkedTo->PositionCoord, center);
		} else {
			dir = DirType(LinkedTo->Path[0]);
		}

		double angle = dir.As_Radian();
		double sine = DetMath::sinf(angle);
		double cosine = DetMath::cosf(angle);

		AccelerationsRemaining = 0;
		MoveRate = 0;
		AccelerationY = 0;
		AccelerationX = 0;

		MoveX = GlobalControls.IntentionalDriftVelocity * cosine;
		MoveY = -(GlobalControls.IntentionalDriftVelocity * sine);
		Speed = GlobalControls.IntentionalDriftVelocity;
		State = STATE_DEPARTING;
		return;
	}

	Drift_Towards(home);
	State = STATE_RECENTERING;
}


void LevitateLocomotionClass::Process_Departing(void)
{
	//nothing
}


bool LevitateLocomotionClass::Validate_TarCom(void)
{
	if (LinkedTo->TarCom != NULL) {
		if (!LinkedTo->TarCom->Is_Techno()) return(false);
		TechnoClass * techno = dynamic_cast<TechnoClass *>(LinkedTo->TarCom);
		if (techno != NULL && techno->IsActive && techno->IsDown) {
			return(true);
		}
		LinkedTo->Assign_Target(NULL);
	}
	return(false);
}


bool LevitateLocomotionClass::Validate_NavCom(void)
{
	if (LinkedTo->NavCom != NULL) {
		if (!LinkedTo->NavCom->Is_Techno()) return(true);
		TechnoClass * techno = dynamic_cast<TechnoClass *>(LinkedTo->NavCom);
		// Objects that aren't on the map, such as passengers, can't be followed.
		if (techno != NULL && techno->IsActive && techno->IsDown) {
			return(true);
		}
		LinkedTo->NavCom = NULL;
	}
	return(false);
}


void LevitateLocomotionClass::Accelerate(double & angle)
{
	// Play the sound only for every fourth thrust.
	if (PropulsionSoundEffects.Count() > 0 && (PropulsionSoundEffectIndex++ & 3) == 0) {
		Sound_Effect((VocType)PropulsionSoundEffects.Pick(NonCriticalRandomNumber));
	}

	AccelerationsRemaining = GlobalControls.AccelerationDuration;

	double sine = DetMath::sinf(angle);
	double cosine = DetMath::cosf(angle);

	AccelerationX = +(GlobalControls.Acceleration * cosine);
	AccelerationY = -(GlobalControls.Acceleration * sine);

	MoveX += GlobalControls.InitialBoost * cosine;
	MoveY -= GlobalControls.InitialBoost * sine;
	Update_Speed();

	ParticleSystemClass *psys = new ParticleSystemClass(ParticleSystemTypes[ParticleSystemTypeClass::From_Name("GasPuffSys")], LinkedTo->PositionCoord);
	ParticleClass *part = psys->Spawn_Held_Particle(LinkedTo->PositionCoord, LinkedTo->PositionCoord);
	part->GasDrift.Z = -12;
	part->GasDrift.X = (int)(cosine * -16.0);
	part->GasDrift.Y = (int)(sine * 16.0);
	MoveRate = GlobalControls.Drag;
	State = STATE_ACCELERATING;
}


void LevitateLocomotionClass::Accelerate_Towards(Coord const & coord)
{
	DirType dir;
	dir.Direction(LinkedTo->PositionCoord, coord);
	double angle = dir.As_Radian();
	Accelerate(angle);
}


void LevitateLocomotionClass::Drift_Towards(Coord const & coord)
{
	Coord position = LinkedTo->PositionCoord;
	Drift(DirType().Direction(position, coord));
	int dx = coord.X - position.X;
	int dy = coord.Y - position.Y;
	// Don't move past the target.
	if (abs(MoveX) > abs(dx)) {
		MoveX = dx;
	}
	if (abs(MoveY) > abs(dy)) {
		MoveY = dy;
	}
}


void LevitateLocomotionClass::Drift(DirType const & dir)
{
	double angle = dir.As_Radian();
	double sine = DetMath::sinf(angle);
	double cosine = DetMath::cosf(angle);

	AccelerationsRemaining = 0;
	MoveRate = 0;
	AccelerationY = 0;
	AccelerationX = 0;

	MoveX = GlobalControls.IntentionalDriftVelocity * cosine;
	MoveY = -GlobalControls.IntentionalDriftVelocity * sine;
	Speed = GlobalControls.IntentionalDriftVelocity;

	State = STATE_DRIFTING;
}


void LevitateLocomotionClass::Decelerate(void)
{
	AccelerationsRemaining = 0;
	State = STATE_DECELERATING;
	MoveRate = GlobalControls.IntentionalDeacceleration;
}


bool LevitateLocomotionClass::Is_In_Proximity(Coord const & coord)
{
	Point2D pt(coord.X, coord.Y);
	Point2D p(LinkedTo->Center_Coord());
	return(pt.Distance_To(p) < GlobalControls.ProximityDistance * CELL_LEPTON);
}


bool LevitateLocomotionClass::Has_Arrived(Coord const & coord)
{
	Point2D pt(coord.X, coord.Y);
	Point2D p(LinkedTo->Center_Coord());
	return(pt.Distance_To(p) < CELL_LEPTON / 2);
}


void LevitateLocomotionClass::Steer_Towards(Coord const & coord)
{
	if (Has_Arrived(coord)) {
		State = STATE_ARRIVED;
		AccelerationsRemaining = 0;
		AccelerationY = 0;
		AccelerationX = 0;
		Speed = 0;
		MoveY = 0;
		MoveX = 0;
	} else {
		if (Is_In_Proximity(coord)) {
			Drift_Towards(coord);
		} else {
			Accelerate_Towards(coord);
		}
	}
}


void LevitateLocomotionClass::Move_AI(void)
{
	double drag = Speed - MoveRate;
	if (drag <= 0.0) {
		MoveY = 0;
		MoveX = 0;
	} else if (Speed > 0.0) {
		double scale = drag / Speed;
		MoveX *= scale;
		MoveY *= scale;
	}

	if (AccelerationsRemaining > 0) {
		MoveX += AccelerationX;
		MoveY += AccelerationY;
		AccelerationsRemaining--;
	}

	Update_Speed();

	Coord coord = LinkedTo->PositionCoord;
	int move_x = (int)MoveX;
	int move_y = (int)MoveY;
	coord.X += move_x;
	coord.Y += move_y;

	if (Is_Not_On_Cell(coord)) {
		bool move = false;
		if (Can_Move_Here(coord)) {
			move = true;
		} else {
			// Try again one lepton further.
			Coord newcoord = coord;
			if (move_x > 0) {
				coord.X++;
			} else if (move_x < 0) {
				newcoord.X--;
			}
			if (move_y > 0) {
				newcoord.Y++;
			} else if (move_y < 0) {
				newcoord.Y--;
			}
			if (Can_Move_Here(newcoord)) {
				move = true;
				coord = newcoord;
			}
		}

		if (move) {
			bool was_down = LinkedTo->IsDown;
			if (was_down) {
				LinkedTo->Mark(MARK_UP);
			}

			Set_Coord(coord);
			BlockTriesRemaining = GlobalControls.MaxBlockCount;

			Update_Bridge_State(coord);

			if (was_down) {
				LinkedTo->Mark(MARK_DOWN);
			}

			if (State == STATE_DEPARTING) {
				MoveRate = GlobalControls.Drag;
				State = STATE_CRUISING;
			}
			return;
		}

		if (BlockTriesRemaining-- <= 0) {
			BlockTriesRemaining = GlobalControls.MaxBlockCount;
			if (Needs_New_Target()) {
				LinkedTo->NavCom = NULL;
			}
		}

		Drift_Towards(Coord_Snap(LinkedTo->PositionCoord));
		State = STATE_RECENTERING;
		return;
	}

	Set_Coord(coord);
}


double LevitateLocomotionClass::Update_Speed(void)
{
	Speed = std::sqrt(MoveX * MoveX + MoveY * MoveY);
	return(Speed);
}


bool LevitateLocomotionClass::Is_Not_On_Cell(Coord const & coord)
{
	return(coord.As_Cell() != LinkedTo->PositionCoord.As_Cell());
}


void LevitateLocomotionClass::Set_Coord(Coord const & coord)
{
	bool was_down = LinkedTo->IsDown;
	LinkedTo->IsDown = false;
	LinkedTo->PositionCoord = coord;
	LinkedTo->IsDown = was_down;
}


bool LevitateLocomotionClass::Can_Move_Here(Coord const & coord)
{
	CellClass * here_cellptr = &Map[(Coord const &)LinkedTo->PositionCoord];
	CellClass * there_cellptr = &Map[coord];
	FacingType facing = FACING_NW;
	while (facing != FACING_NONE) {
		if (&here_cellptr->Adjacent_Cell(facing) == there_cellptr) break;
		facing = Facing_Sub(facing, FACING_45);
	}

	switch (LinkedTo->Can_Enter_Cell(&Map[coord], facing, LinkedTo->Get_Cell_Height())) {
		case MOVE_OK:
		case MOVE_MOVING_BLOCK:
			return(true);

		case MOVE_DESTROYABLE:
			{
				// Infantry and vehicles don't block the way, but buildings do.
				bool all_foot = true;
				ObjectClass * occupier;
				CellClass * cellptr = &Map[coord];
				if (abs(coord.Z - LinkedTo->PositionCoord.Z) < 2 * CELL_LEPTON) {
					occupier = cellptr->Cell_Occupier(false);
				} else if (cellptr->IsBridgeDeck) {
					occupier = cellptr->Cell_Occupier(true);
				} else {
					occupier = NULL;
				}
				while (all_foot && occupier != NULL) {
					if (occupier->IsActive && occupier->IsDown) {
						all_foot = occupier->Is_Foot();
					}
					occupier = occupier->Next;
				}
				return(all_foot);
			}

		default:
			return(false);
	}
	return(false);
}


void LevitateLocomotionClass::Update_Bridge_State(Coord const & coord)
{
	CellClass * cellptr = &Map[coord];
	if (!LinkedTo->IsOnBridge && cellptr->IsUnderBridge && LinkedTo->HeightAGL >= BRIDGE_LEPTON_HEIGHT) {
		LinkedTo->IsOnBridge = true;
	}
	if (LinkedTo->IsOnBridge == true && !cellptr->IsUnderBridge) {
		LinkedTo->IsOnBridge = false;
	}
}


bool LevitateLocomotionClass::Needs_New_Target(void)
{
	if (Validate_TarCom()) {
		return(false);
	}
	if (Validate_NavCom()) {
		return(false);
	}
	return(true);
}


bool LevitateLocomotionClass::Process(void)
{
	State_AI();

	Move_AI();
	if (Is_Moving_Now() && (Frame % 10) == 0) {
		if (!LinkedTo->IsOnBridge && !LinkedTo->TClass->IsUnderwater && LinkedTo->Get_Cell_Ptr()->Land_Type() == LAND_WATER && Rule->Wake != NULL) {
			new AnimClass(Rule->Wake, LinkedTo->PositionCoord);
		}

	}
	Hover_AI();

	return(Is_Moving());
}


bool LevitateLocomotionClass::Is_Moving(void)
{
	return(State != STATE_IDLE);
}


bool LevitateLocomotionClass::Is_Moving_Now(void)
{
	return(State != STATE_IDLE);
}


Coord LevitateLocomotionClass::Destination(void)
{
	return(COORD_NONE);
}


Coord LevitateLocomotionClass::Head_To_Coord(void)
{
	return(LinkedTo->PositionCoord);
}


void LevitateLocomotionClass::Stop(void)
{
	LinkedTo->Assign_Destination(NULL);
	LinkedTo->Set_Speed(0);
}


ClassID LevitateLocomotionClass::Class_ID(void) const
{
	return(ClassID_LevitateLocomotion);
}


void LevitateLocomotionClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(State);
	stream.Serialize(Speed);
	stream.Serialize(MoveX);
	stream.Serialize(MoveY);
	stream.Serialize(AccelerationX);
	stream.Serialize(AccelerationY);
	stream.Serialize(AccelerationsRemaining);
	stream.Serialize(BlockTriesRemaining);
	stream.Serialize(MoveRate);
	stream.Serialize(Dampen);
}


LayerType LevitateLocomotionClass::In_Which_Layer(void)
{
	return(LAYER_GROUND);
}


void LevitateLocomotionClass::Read_INI(CCINIClass const & ini)
{
	GlobalControls.Drag = ini.Get_Float(INI_NAME, "Drag", GlobalControls.Drag);
	GlobalControls.MaxVelocityWhenHappy = ini.Get_Float(INI_NAME, "MaxVelocityWhenHappy", GlobalControls.MaxVelocityWhenHappy);
	GlobalControls.MaxVelocityWhenFollowing = ini.Get_Float(INI_NAME, "MaxVelocityWhenFollowing", GlobalControls.MaxVelocityWhenFollowing);
	GlobalControls.MaxVelocityWhenPissedOff = ini.Get_Float(INI_NAME, "MaxVelocityWhenPissedOff", GlobalControls.MaxVelocityWhenPissedOff);
	GlobalControls.AccelerationProbability = ini.Get_Float(INI_NAME, "AccelerationProbability", GlobalControls.AccelerationProbability);
	GlobalControls.AccelerationDuration = ini.Get_Int(INI_NAME, "AccelerationDuration", GlobalControls.AccelerationDuration);
	GlobalControls.Acceleration = ini.Get_Float(INI_NAME, "Acceleration", GlobalControls.Acceleration);
	GlobalControls.InitialBoost = ini.Get_Float(INI_NAME, "InitialBoost", GlobalControls.InitialBoost);
	GlobalControls.MaxBlockCount = ini.Get_Int(INI_NAME, "MaxBlockCount", GlobalControls.MaxBlockCount);
	PropulsionSoundEffects = ini.Get_VocType_List(ini, INI_NAME, "PropulsionSoundEffect", PropulsionSoundEffects);
	GlobalControls.IntentionalDeacceleration = ini.Get_Float(INI_NAME, "IntentionalDeacceleration", GlobalControls.IntentionalDeacceleration);
	GlobalControls.IntentionalDriftVelocity = ini.Get_Float(INI_NAME, "IntentionalDriftVelocity", GlobalControls.IntentionalDriftVelocity);
	GlobalControls.ProximityDistance = ini.Get_Float(INI_NAME, "ProximityDistance", GlobalControls.ProximityDistance);
}


void LevitateLocomotionClass::Mark_All_Occupation_Bits(int mark)
{
	if (mark == MARK_UP) {
		LinkedTo->Clear_Occupy_Bit(LinkedTo->PositionCoord);
	} else {
		LinkedTo->Set_Occupy_Bit(LinkedTo->PositionCoord);
	}
}
