/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "cellspread.h"

#include <algorithm>


// The probability, from 0 to 1, that an explosion leaves one effect on a cell.
struct CellEffectChance
{
	double Chance = 0.0;

	// The fraction of Chance that remains at the edge of the blast.
	double PercentAtMax = 1.0;

	// A range of zero is a blast with no radius, which has the full chance.
	constexpr double At(int distance, int range) const
	{
		return(std::clamp(Chance * Cell_Spread_Falloff(range, distance, PercentAtMax), 0.0, 1.0));
	}
};


// What an explosion leaves on one cell. A cell never gets both a scorch mark and a crater.
struct CellEffects
{
	bool IsScorch = false;
	bool IsCrater = false;
	bool IsAnim = false;
};


/// <summary>
/// Picks the effects for one cell from the chance of each. An effect with no chance does not call
/// probability_of, so a warhead without these settings draws no random number.
/// </summary>
template<class Roll>
CellEffects Pick_Cell_Effects(double scorch, double crater, double anim, Roll probability_of)
{
	CellEffects effects;
	effects.IsScorch = scorch > 0.0 && probability_of(scorch);
	effects.IsCrater = !effects.IsScorch && crater > 0.0 && probability_of(crater);
	effects.IsAnim = anim > 0.0 && probability_of(anim);
	return(effects);
}


// An explosion leaves cell effects only within one terrain level of the ground at its impact.
constexpr bool Is_Near_Ground(int height, int ground, int level)
{
	int const above = height - ground;
	return(above < level && above > -level);
}
