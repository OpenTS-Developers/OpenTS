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

#include "abstype.h"
#include "coord.h"
#include "ftimer.h"
#include "nodes.h"
#include "priority.h"
#include "timer.h"
#include "typelist.h"

#include "tiberium.hh"

class CCINIClass;
class OverlayTypeClass;
class AnimTypeClass;


class TiberiumClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:

		TiberiumClass(char const * ininame = NULL);
		virtual ~TiberiumClass() override;

		virtual ClassID Class_ID(void) const override;
		virtual bool Load(SaveStreamClass & stream) override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual void Detach(AbstractClass const * target, bool all = true) override;
		virtual RTTIType Fetch_RTTI(void) const override { return(RTTI_TIBERIUM); }
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual int Fetch_Heap_ID(void) const override { return(HeapID); }
		virtual bool Read_INI(CCINIClass const & ini) override;

		static TiberiumClass * Find_Or_Make(char const * name);

		static void Tiberium_Spread(void);
		static void Init_Tiberium_Spread_System(void);
		static void Deinit_Tiberium_Spread_System(void);

		void Spread_AI(void);
		void Init_Spread(void);
		void Recalc_Spread(void);
		void Clear_Spread(void);
		void Queue_Spread(Cell const & cell);

		static void Clear_Spread_State(Cell const & cell);

		static void Tiberium_Growth(void);
		static void Init_Tiberium_Growth_System(void);
		static void Deinit_Tiberium_Growth_System(void);

		void Growth_AI(void);
		void Init_Growth(void);
		void Recalc_Growth(void);
		void Clear_Growth(void);
		void Queue_Growth(Cell const & cell);

		int Damage_To_Infantry(void) const;

		static void Post_Load_Game(void);

		TiberiumType HeapID;

		// Game frames between two updates, and the part of the queue that one update can process.
		int SpreadDelay;

		double SpreadPercentage;

		int GrowthDelay;

		double GrowthPercentage;

		int CreditValue;

		int Power;

		int Color;

		TypeList<AnimTypeClass const *> Debris;

		OverlayTypeClass const * Overlay;

		// Number of growth stages.
		int FrameCount;

		// Number of overlay types for flat cells, starting with Overlay, and for slopes, which come
		// after them.
		int Variety;

		int RampVariety;

		// Counts what was added since Recalc_Spread. Taking a cell out of the queue doesn't change
		// it.
		int SpreadCount;

		PriorityQueueClass<CellNode> SpreadQueue;

		// One entry per cell, see Map_Cell_Index. True if the cell is in the queue.
		bool * SpreadState;

		CDTimerClass<FrameTimerClass> SpreadTimer;

		int GrowthCount;

		PriorityQueueClass<CellNode> GrowthQueue;

		bool * GrowthState;

		CDTimerClass<FrameTimerClass> GrowthTimer;

		// -1 for a tenth of Power, but at least 1.
		int DamageToInfantry;
};

extern DynamicVectorClass<TiberiumClass *> Tiberiums;
