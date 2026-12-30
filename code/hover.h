/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#pragma once

#include "face.h"
#include "facing.h"
#include "ftimer.h"
#include "ipiggy.h"
#include "loco.h"
#include "matrix3d.h"
#include "timer.h"

#include "mark.hh"
#include "move.hh"

class HoverLocomotionClass : public LocomotionClass
{
		typedef LocomotionClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		HoverLocomotionClass(void);
		virtual ~HoverLocomotionClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual void Link_To_Object(void *pointer) override;
		virtual bool Is_Moving(void) override;
		virtual Coord Destination(void) override;
		virtual Coord Head_To_Coord(void) override;
		virtual Matrix3D Draw_Matrix(int *key) override;
		virtual bool Process(void) override;
		virtual void Move_To(Coord to) override;
		virtual void Stop_Moving(void) override;
		virtual void Do_Turn(DirType coord) override;
		virtual bool Power_Off(void) override;
		virtual bool Is_Powered(void) override;
		virtual bool Is_Ion_Sensitive(void) override;
		virtual bool Push(DirType dir) override;
		virtual bool Shove(DirType dir) override;
		virtual LayerType In_Which_Layer(void) override;
		virtual bool Is_Moving_Now(void) override;
		virtual void Mark_All_Occupation_Bits(int mark) override;
		virtual bool Is_Moving_Here(Coord to) override;

	private:

		Coord DestinationCoord;

		/*
		**	This is the coordinate that the unit is heading to
		**	as an immediate destination. This coordinate is never further
		**	than once cell (or track) from the unit's location. When this coordinate
		**	is reached, then the next location in the path list becomes the
		**	next HeadTo coordinate.
		*/
		Coord HeadToCoord;

		// The direction of movement. The body can point elsewhere.
		FacingClass Facing;

		// The speed to reach, as a share of the maximum speed, despite the name.
		double Height;

		// The current speed, as a share of the maximum speed, despite the name.
		double Acceleration;

		// Multiplier for Height. Above 1 on a straight way.
		double Boost;

		// Vertical speed in leptons per frame, despite the name.
		double Bounciness;

		bool WasShoved;

		// How far the unit spins per frame, in 1/256 of a turn. The sign is the direction.
		int ShoveAccum;

		bool WasPushed;

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		void Gravity_AI(void);
		void Do_Shove(void);
		MoveType While_Moving(bool);
		bool Is_Moving1(void);
		void Stop(void);
		void Stop_Driver(void);
		void Motion_AI(void);
		bool Reduce_Path_Length(void);
		void Start_Of_Move(int);
		void Start(void);

};
