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

#include "ftimer.h"
#include "loco.h"
#include "timer.h"


class TunnelLocomotionClass : public LocomotionClass
{
		typedef LocomotionClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		TunnelLocomotionClass(void);

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual bool Is_Moving(void) override;
		virtual bool Is_Moving_Now(void) override;
		virtual Coord Destination(void) override;
		virtual void Move_To(Coord to) override;
		virtual void Stop_Moving(void) override;
		virtual bool Process(void) override;
		virtual VisualType Visual_Character(bool flag) override;
		virtual Matrix3D Draw_Matrix(int *key) override;
		virtual int Z_Adjust(void) override;
		virtual ZGradientType Z_Gradient(void) override;
		virtual bool Is_To_Have_Shadow(void) override;
		virtual MoveType Can_Enter_Cell(Cell cell) override;
		virtual void Do_Turn(DirType coord) override;
		virtual LayerType In_Which_Layer(void) override;
		virtual FireErrorType Can_Fire(void) override;
		virtual bool Is_Surfacing(void) override;

		void Process_Turning(void);
		void Process_Digging_In(void);
		void Process_Descending(void);
		void Process_Tunneling(void);
		void Process_Ascending(void);
		void Process_Emerging(void);
		void Process_Aborting(void);

	private:
		enum {
			STATE_IDLE,			// On the ground.
			STATE_TURNING,		// Turns toward the destination.
			STATE_DIGGING_IN,	// Tilts down.
			STATE_DESCENDING,
			STATE_TUNNELING,	// Moves underground.
			STATE_ASCENDING,
			STATE_EMERGING,		// Levels out on the ground.
			STATE_ABORTING,		// Levels out after a stop while digging in.
		} State;

		Coord DestinationCoord;
		ProgressTimerClass<FrameTimerClass> DigTimer;	// For the tilting when it digs in or comes up.
		bool IsUnderground;								// Unused.
};
