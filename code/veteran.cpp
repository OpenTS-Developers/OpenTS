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

/* $Header: /CounterStrike/CREW.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : CREW.CPP                                                     *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : April 23, 1994                                               *
 *                                                                                             *
 *                  Last Update : April 23, 1994   [JLB]                                       *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "veteran.h"

#include "_rules.h"
#include "globals.h"
#include "rules.h"

#include <algorithm>

static const char *AbilityName[ABILITY_COUNT] = {
	"FASTER",
	"STRONGER",
	"FIREPOWER",
	"SCATTER",
	"ROF",
	"SIGHT",
	"CLOAK",
	"TIBERIUM_PROOF",
	"VEIN_PROOF",
	"SELF_HEAL",
	"EXPLODES",
	"RADAR_INVISIBLE",
	"SENSORS",
	"FEARLESS",
	"C4",
	"TIBERIUM_HEAL",
	"GUARD_AREA",
	"CRUSHER"
};


AbilityType Ability_From_Name(const char *name)
{
	for (int ability = ABILITY_FIRST; ability < ABILITY_COUNT; ability++) {
		if (stricmp(AbilityName[ability], name) == 0) {
			return((AbilityType)ability);
		}
	}
	return(ABILITY_NONE);
}


VeterancyClass::VeterancyClass(PromotedCallback callback) :
	On_Unit_Promoted_Callback(std::move(callback)),
	Experience(0)
{
}


VeterancyClass::~VeterancyClass(void)
{
}


/// <summary>
/// Limited to VeteranCap. The callback is only called for a higher rank.
/// </summary>
void VeterancyClass::Set_Experience(double value, bool silent)
{
	auto old_rank = Get_Rank();

	Experience = std::min(value, Rule->VeteranCap);

	auto new_rank = Get_Rank();

	if (new_rank > old_rank) {
		On_Unit_Promoted_Callback(silent);
	}
}


/// <summary>
/// Call this for the object that made the kill.
/// </summary>
/// <param name="cost">Cost of the object that made the kill.</param>
/// <param name="value">Points for the destroyed object.</param>
void VeterancyClass::Made_A_Kill(int cost, int value)
{
	double experience_earned = value / (cost * Rule->VeteranRatio);	
	Set_Experience(Experience + experience_earned);
}


bool VeterancyClass::Is_Veteran(void) const
{
	return(Experience >= 1 && Experience < 2);
}


bool VeterancyClass::Is_Rookie(void) const
{
	return(Experience >= 0 && Experience < 1);
}


bool VeterancyClass::Is_Dumbass(void) const
{
	return(Experience < 0);
}


bool VeterancyClass::Is_Elite(void) const
{
	return(Experience >= 2);
}


void VeterancyClass::Set_Dumbass()
{
	Set_Experience(-.25);
}


void VeterancyClass::Set_Rookie()
{
	Set_Experience(0);
}


void VeterancyClass::Set_Veteran(bool silent)
{
	Set_Experience(1, silent);
}


void VeterancyClass::Set_Elite(bool silent)
{
	Set_Experience(2, silent);
}


/// <summary>
/// Returns percent, as in map files. 100 is a veteran and 200 is elite.
/// </summary>
int VeterancyClass::To_Integer(void) const
{
	return(int(Experience * 100));
}


/// <summary>
/// Takes percent, as in map files. 100 is a veteran and 200 is elite.
/// </summary>
void VeterancyClass::From_Integer(int value)
{
	Set_Experience(value / 100.0, false);
}


VeterancyRankType VeterancyClass::Get_Rank() const
{
	if (Is_Elite()) {
		return RANK_ELITE;
	}
	if (Is_Veteran()) {
		return RANK_VETERAN;
	}
	if (Is_Rookie()) {
		return RANK_ROOKIE;
	}

	return RANK_DUMBASS;
}


double VeterancyClass::Get_Experience() const {
	return Experience;
}
