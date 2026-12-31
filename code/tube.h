/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "abstract.h"
#include "coord.h"
#include "globals.h"

#include "facing.hh"

#include <vector>

class CCINIClass;


// One direction of a tunnel. The way back is another tube.
class TubeClass : public AbstractClass
{
		typedef AbstractClass BASECLASS;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

	public:
		TubeClass(Cell const &cell = CELL_NONE, FacingType dir = FACING_N);

		virtual ~TubeClass(void) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;

		static void Assign_Tubes(void);
		static void Write_INI(CCINIClass & ini);
		static void Read_INI(CCINIClass const & ini);

		bool Not_In_Tube(Cell const & cell) const;
		void Add_Direction(FacingType dir);

	public:
		Cell Enter;

		Cell Exit;

		FacingType EnterDir;

		// The moves from Enter to Exit.
		std::vector<FacingType> Dirs;

		static char const * INI_NAME;
};
