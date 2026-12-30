/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "facing.h"
#include "loco.h"
#include "typelist.h"

class CCINIClass;


class LevitateLocomotionClass : public LocomotionClass
{
		typedef LocomotionClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		LevitateLocomotionClass(void);
		virtual ~LevitateLocomotionClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual void Link_To_Object(void *pointer) override;
		virtual bool Is_Moving(void) override;
		virtual Coord Destination(void) override;
		virtual Coord Head_To_Coord(void) override;
		virtual bool Process(void) override;
		virtual LayerType In_Which_Layer(void) override;
		virtual bool Is_Moving_Now(void) override;
		virtual void Mark_All_Occupation_Bits(int mark) override;


		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		void Hover_AI(void);

		void State_AI(void);
		void Process_Idle(void);
		void Process_Accelerating(void);
		void Process_Cruising(void);
		void Process_Decelerating(void);
		void Process_Drifting(void);
		void Process_Arrived(void);
		void Process_Recentering(void);

		void Process_Departing(void);

		bool Validate_TarCom(void);
		bool Validate_NavCom(void);

		void Accelerate(double&);
		void Accelerate_Towards(Coord const & coord);
		void Drift_Towards(Coord const & coord);
		void Drift(DirType const & dir);
		void Decelerate(void);
		bool Is_In_Proximity(Coord const & coord);
		bool Has_Arrived(Coord const & coord);

		void Steer_Towards(Coord const & coord);
		void Move_AI(void);
		double Update_Speed(void);
		bool Is_Not_On_Cell(Coord const & coord);
		void Set_Coord(Coord const & coord);
		bool Can_Move_Here(Coord const & coord);
		void Update_Bridge_State(Coord const & coord);
		bool Needs_New_Target(void);
		void Stop(void);

		static void Read_INI(CCINIClass const & ini);

	private:
		enum {
			STATE_IDLE,			// Stands still, or starts to move at random.
			STATE_ACCELERATING,	// Thrusts for AccelerationDuration frames.
			STATE_CRUISING,		// Glides and is slowed down by Drag.
			STATE_DECELERATING,	// Brakes to a stop.
			STATE_DRIFTING,		// Moves slowly to a target nearby.
			STATE_ARRIVED,		// Less than half a cell from the target.
			STATE_RECENTERING,	// Was blocked and moves back to the center of the cell.
			STATE_DEPARTING,	// Leaves the center of the cell in a new direction.
		} State;

		// All speeds are in leptons per frame.
		double Speed;

		double MoveX;
		double MoveY;

		double AccelerationX;
		double AccelerationY;

		// In frames.
		int AccelerationsRemaining;

		// How often the unit may still be blocked before it gives up its destination.
		int BlockTriesRemaining;

		// The speed that is lost per frame, despite the name.
		double MoveRate;

		// Vertical speed in leptons per frame, despite the name.
		double Dampen;

	private:
		static struct GlobalControlsStruct {
			double Drag;

			// Happy: without a target. Following: moves to a destination. PissedOff: attacks.
			double MaxVelocityWhenHappy;
			double MaxVelocityWhenFollowing;
			double MaxVelocityWhenPissedOff;

			// Per frame, from 0 to 1.
			double AccelerationProbability;

			// In frames.
			int AccelerationDuration;

			double Acceleration;

			double InitialBoost;

			int MaxBlockCount;

			double IntentionalDeacceleration;

			double IntentionalDriftVelocity;

			// In cells.
			double ProximityDistance;
		} GlobalControls;

		static TypeList<int> PropulsionSoundEffects;

		static char const * INI_NAME;
};
