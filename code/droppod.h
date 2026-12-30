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


class DropPodLocomotionClass : public LocomotionClass, public IPiggyback
{
		typedef LocomotionClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		DropPodLocomotionClass(void);
		virtual ~DropPodLocomotionClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;


		virtual bool Is_Moving(void) override;
		virtual Coord Destination(void) override;
		virtual void Move_To(Coord to) override;
		virtual void Stop_Moving(void) override;
		virtual bool Process(void) override;
		virtual LayerType In_Which_Layer(void) override;
		virtual int Drawing_Code(void) override;

		virtual bool Begin_Piggyback(std::unique_ptr<ILocomotion> & carried) override;
		virtual std::unique_ptr<ILocomotion> End_Piggyback(void) override;
		virtual bool Is_Ok_To_End(void) override;
		virtual bool Is_Piggybacking(void) override {return(Piggybacker != nullptr);}

	private:
		// The side that the drop pod comes from.
		enum DropPodDirType {
			DPOD_DIR_NE,
			DPOD_DIR_NW,
			DPOD_DIR_SE,
			DPOD_DIR_SW,
		};

		int Direction;

		Coord DestinationCoord;

		std::unique_ptr<ILocomotion> Piggybacker;
};
