/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "coord.h"

#include <algorithm>
#include <climits>


// Converts a CellSpread= radius of zero or more to leptons, rounded down. A radius above twice the
// width of the largest map counts as that width, which keeps the result within an int.
constexpr int Cell_Spread_Range(double cells)
{
	return((int)(std::min(cells, 2.0 * MAP_CELL_W) * CELL_LEPTON_W));
}


// The edge is inside the radius, so that an object there takes the PercentAtMax= share.
constexpr bool Is_In_Cell_Spread(int distance, int range)
{
	return(distance <= range);
}


// Returns how many cells away from the impact cell an object within the range can stand.
constexpr int Cell_Spread_Reach(int range)
{
	return((range + CELL_LEPTON_W - 1) / CELL_LEPTON_W);
}


// Returns the fraction of the damage left at the distance: all of it at the impact, and exactly
// percent_at_max at the range and beyond. The fraction is never negative, so damage cannot heal.
constexpr double Cell_Spread_Falloff(int range, int distance, double percent_at_max)
{
	if (range <= 0) return(1.0);

	// Dividing first keeps the fraction exact at the impact, where a rounding error would cost a point.
	double remaining = (double)(range - std::clamp(distance, 0, range)) / range;
	return(std::max(percent_at_max + (1.0 - percent_at_max) * remaining, 0.0));
}


// Returns the distance from an impact to the nearest cell of an occupy list, or zero when the impact
// is in one of the cells. An empty list returns INT_MAX. distance_to measures from the impact to a cell.
template<typename Measure>
int Nearest_Occupied_Distance(Cell const & impact, Cell const & origin, Cell const * list, Measure distance_to)
{
	int nearest = INT_MAX;
	for (; *list != REFRESH_EOL; list++) {
		Cell cell(origin + *list);
		if (cell == impact) return(0);
		nearest = std::min(nearest, (int)distance_to(cell));
	}
	return(nearest);
}
