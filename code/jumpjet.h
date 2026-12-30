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


class JumpjetLocomotionClass : public LocomotionClass
{
		typedef LocomotionClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		JumpjetLocomotionClass(void);
		virtual ~JumpjetLocomotionClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual bool Is_Moving(void) override;
		virtual Coord Destination(void) override;
		virtual Coord Head_To_Coord(void) override;
		virtual bool Process(void) override;
		virtual void Move_To(Coord to) override;
		virtual void Stop_Moving(void) override;
		virtual void Do_Turn(DirType coord) override;
		virtual LayerType In_Which_Layer(void) override;
		virtual bool Is_Moving_Now(void) override;
		virtual void Mark_All_Occupation_Bits(int mark) override;

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		void Process_Grounded(void);
		void Process_Ascent(void);
		void Process_Hover(void);
		void Process_Cruise(void);
		void Process_Descent(void);
		void Process_Unknown(void);
		void Movement_AI(void);
		Coord Closest_Free_Spot(Coord const & to) const;
		int Desired_Flight_Level(void) const;

	private:
		// The final destination.
		Coord HeadToCoord;

		bool IsMoving;

		enum ProcessStateType {
			GROUNDED,
			ASCENDING,
			HOVERING,
			CRUISING,
			DESCENDING,
			UNKNOWN,	// Unused.
		} CurrentState;

		FacingClass Facing;

		// In leptons per frame.
		double CurrentSpeed;
		double TargetSpeed;

		// In leptons above the ground.
		int FlightLevel;

		// In radians.
		double CurrentWobble;

		// The landing spot has been reserved.
		bool IsLanding;
};
