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

#include "ipiggy.h"
#include "loco.h"

#include <memory>


class WalkLocomotionClass : public LocomotionClass, public IPiggyback
{
		typedef LocomotionClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		WalkLocomotionClass(void);
		virtual ~WalkLocomotionClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;


		virtual bool Begin_Piggyback(std::unique_ptr<ILocomotion> & carried) override;
		virtual std::unique_ptr<ILocomotion> End_Piggyback(void) override;
		virtual bool Is_Ok_To_End(void) override;
		virtual bool Is_Piggybacking(void) override {return(Piggybacker != nullptr);}

		virtual bool Is_Moving(void) override;
		virtual Coord Destination(void) override;
		virtual Coord Head_To_Coord(void) override;
		virtual bool Process(void) override;
		virtual void Move_To(Coord to) override;
		virtual void Stop_Moving(void) override;
		virtual void Do_Turn(DirType dir) override;
		virtual LayerType In_Which_Layer(void) override;
		virtual void Force_Immediate_Destination(Coord coord) override;
		virtual bool Is_Moving_Now(void) override;
		virtual void Mark_All_Occupation_Bits(int mark) override;
		virtual bool Is_Moving_Here(Coord to) override;
		virtual bool Is_Really_Moving_Now(void) override;
		virtual void Stop_Movement_Animation(void) override {IsReallyMoving = false;};

		void Movement_AI(bool first_pass);
		bool Mark_Head_To(Coord const & coord);

	private:
		Coord DestinationCoord;

		// The next spot in a cell. It is reserved for this soldier.
		Coord HeadToCoord;

		bool IsMoving;

		// Stops the previous locomotor from being restored during Movement_AI.
		bool IsProcessingMovement;

		// False while the way is blocked. Used for the walking animation.
		bool IsReallyMoving;

		std::unique_ptr<ILocomotion> Piggybacker;
};
