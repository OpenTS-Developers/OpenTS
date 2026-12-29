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

/* $Header: /CounterStrike/FLY.H 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : FLY.H                                                        *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : April 24, 1994                                               *
 *                                                                                             *
 *                  Last Update : April 24, 1994   [JLB]                                       *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "ipiggy.h"
#include "loco.h"

enum ImpactType {
	IMPACT_NONE,		// No movement (of significance) occurred.
	IMPACT_NORMAL,		// Some (non eventful) movement occurred.
	IMPACT_EDGE			// The edge of the world was reached.
};

class DirType;

/****************************************************************************
**	Flying objects are handled by this class definition.
*/
class FlyLocomotionClass : public LocomotionClass
{
		typedef LocomotionClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		FlyLocomotionClass(void);
		virtual ~FlyLocomotionClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual bool Is_Moving(void) override;
		virtual bool Is_Moving_Now(void) override;
		virtual Coord Destination(void) override;
		virtual void Move_To(Coord to) override;
		virtual void Stop_Moving(void) override;
		virtual bool Process(void) override;
		virtual Matrix3D Draw_Matrix(int *key) override;
		virtual Point2D Draw_Point(void) override;
		virtual Point2D Shadow_Point(void) override;
		virtual Matrix3D Shadow_Matrix(int *key) override;
		virtual void Do_Turn(DirType coord) override;
		virtual LayerType In_Which_Layer(void) override;
		virtual bool Power_Off(void) override;
		virtual bool Is_Powered(void) override;
		virtual bool Is_Ion_Sensitive(void) override;
		virtual int Apparent_Speed(void) override;
		virtual int Get_Status(void) override;
		virtual void Acquire_Hunter_Seeker_Target(void) override;

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		bool Landing_Takeoff_AI(void);
		bool Edge_Of_World_AI(void);
		void Movement_AI(void);
		ImpactType Physics(Coord & coord, DirType facing);
		void Rotation_AI(void);

		/*
		**	State machine support routines.
		*/
		bool Process_Take_Off(void);
		bool Process_Landing(void);

		int Nearing_Target(bool stage_approach, Coord coord);

		void Take_Off(void);
		void Land(void);
		bool Is_In_Flight(void);
		void Tumble(void);
		bool Needs_To_Land(void);
		bool Is_Locked_To_Straight_Flight(void);
		bool Should_Continue_Strafe_Pass() const;

	private:
		Coord DestinationCoord;

		Coord HeadToCoord;	// Unused.

		bool IsMoving;

		// The height to fly at, in leptons above the ground.
		int FlightLevel;

		// From 0 to 1, as a share of the maximum speed.
		double TargetSpeed;
		double CurrentSpeed;

		/*
		**	Aircraft can be in either state of landing, taking off, or in steady altitude.
		**	These flags are used to control transition between flying and landing. It is
		**	necessary to handle the transition in this manner so that it occurs smoothly
		**	during the graphic processing section.
		*/
		bool IsTakingOff;
		bool IsLanding;
		// The landing sound and animation have been started.
		bool CommencedLanding;

		bool IsTumbling;

		// How far the aircraft spins per frame without power, in 1/256 of a turn. The sign is the
		// direction.
		int CurrentROT;

		// Falling speed in leptons per frame, despite the name.
		int Riser;

		// Misleading name: the aircraft flies past the destination or attacks from the air, so it
		// doesn't land there.
		bool IsElevating;
};
