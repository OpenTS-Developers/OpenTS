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


class LightConvertClass;
template<class T> class DynamicVectorClass;


class LightSourceClass : public AbstractClass
{
		typedef AbstractClass BASECLASS;

	public:
		LightSourceClass(Coord coord, int visibility, int intensity, int red, int green, int blue);
		LightSourceClass(void);
		virtual ~LightSourceClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		static void Reset(void);
		static void Process_Lighting(int time_budget_ms, bool force = false);

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine &) const override;

		bool Is_Enabled(void) const {return(IsEnabled);};
		void Enable(bool update = false);
		void Disable(bool update = false);
		void Recalculate_Affected_Cells(bool defer = false);

	public:
		class PendingCellClass
		{
			public:
				PendingCellClass(Cell cell) :
					Converter(NULL),
					Intensity(0x10000),
					Ambient(0),
					Brightness(1000),
					TileBrightness(1000),
					AltBrightness(1000),
					CellID(cell)
				{
				}

			public:
				LightConvertClass * Converter;

				// 16.16 fixed point.
				unsigned int Intensity;
				unsigned short Ambient;
				unsigned short Brightness;
				unsigned short TileBrightness;
				unsigned short AltBrightness;

				Cell CellID;
		};

	public:
		// Added to the light of the cells. 1000 is the normal light.
		int Intensity;

		int RedTint;
		int GreenTint;
		int BlueTint;

		Coord Position;

		// Radius in leptons.
		int Visibility;

	private:
		bool IsEnabled;

		static DynamicVectorClass<PendingCellClass *> PendingCells;

	public:
		// While this is false, lights don't update the cells.
		static bool Recalc;
};

extern DynamicVectorClass<LightSourceClass *> LightSources;
