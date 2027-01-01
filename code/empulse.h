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
#include "rect.h"

class Cell;
class TechnoClass;
template<class T> class DynamicVectorClass;

class EMPulseClass : public AbstractClass
{
		typedef AbstractClass BASECLASS;

	public:
		EMPulseClass(Cell cell, int spread, int duration, TechnoClass *source);
		EMPulseClass(void);
		virtual ~EMPulseClass(void) override;

		virtual void Compute_CRC(CRCEngine &crc) const override;

		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_EMPULSE);}

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		static void Update_All(void);
		static void Reset(void);

		static DynamicVectorClass<EMPulseClass *> EMPulses;

	private:
		void Create(TechnoClass * source);
		void Destroy(void);

		Cell CellID;

		// In cells.
		int Spread;

		int CreationFrame;

		// In frames.
		int Duration;
};

void Update_EMPulses(void);
