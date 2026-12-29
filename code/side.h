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
#include "rgb.h"
#include "typelist.h"

#include "side.hh"

#define SCREEN_TEXT_DEFAULT_COLOR RGBClass(255, 255, 255)

class BuildingTypeClass;
class UnitTypeClass;


class SideClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:
		SideClass(char const * ininame = NULL);
		virtual ~SideClass() override;

		virtual ClassID Class_ID(void) const override;

		/*
		**	Query functions.
		*/
		virtual void Serialize(SaveStreamClass & stream) override;

		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_SIDE);}
		virtual void Compute_CRC(CRCEngine &) const override;

		static SideType From_Name(char const * name);

		virtual bool Read_INI(CCINIClass const & ini) override;

	public:
		TypeList<int> Houses;

		BuildingTypeClass const * RegularPowerPlant;
		BuildingTypeClass const * AdvancedPowerPlant;
		BuildingTypeClass const * PowerTurbine;
		UnitTypeClass const * HunterSeeker;
		TypeList<BuildingTypeClass const *> AIWallTowers;
		double AIBaseDefenseCoefficient;
		double AIWallDefense;
		double AIWallDefenseCoefficient;
		bool IsAIBuildsWalls;
		// Number of extra base defenses in the base plan. Multiplied by 3 for DIFF_EASY, 2 for
		// DIFF_NORMAL and 1 for DIFF_HARD.
		int AIBaseDefensePlaceholders;
		bool IsAIBaseDefensesWithWalls;

		RGBClass ScreenTextColor;

		InfantryTypeClass const * Crew;
		InfantryTypeClass const * Engineer;
		InfantryTypeClass const * Technician;
		InfantryTypeClass const * Disguise;
		int SurvivorDivisor;	// -1 uses the value from [General].
};
