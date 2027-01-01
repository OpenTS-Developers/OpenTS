/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "aircrafttracker.h"

#include "foot.h"
#include "savestream.h"

#include <algorithm>
#include <cassert>


// Units can be outside of the map. They belong to the closest region.
int AircraftTrackerClass::Region_At(int x, int y)
{
	int const region_x = std::clamp(x, 0, MAP_CELL_W - 1) / REGION_SIZE;
	int const region_y = std::clamp(y, 0, MAP_CELL_H - 1) / REGION_SIZE;
	return(region_x + region_y * REGIONS_W);
}


/// <summary>
/// Call this again after the unit has moved.
/// </summary>
void AircraftTrackerClass::Track(FootClass * foot)
{
	Cell const cell = foot->PositionCell;
	int const region = Region_At(cell.X, cell.Y);
	if (region != foot->AirRegion) {
		Untrack(foot);
		Regions[region].push_back(foot);
		foot->AirRegion = region;
	}
}


void AircraftTrackerClass::Untrack(FootClass * foot)
{
	if (foot->AirRegion != AIR_REGION_NONE) {
		std::erase(Regions[foot->AirRegion], foot);
		foot->AirRegion = AIR_REGION_NONE;
	}
}


/// <summary>
/// The units aren't changed, so they have to be deleted too.
/// </summary>
void AircraftTrackerClass::Clear(void)
{
	for (std::vector<FootClass *> & region : Regions) {
		region.clear();
	}
}


/// <summary>
/// Some of the units can be farther away than the range, so check their distance.
/// </summary>
/// <param name="range">In cells.</param>
std::vector<FootClass *> AircraftTrackerClass::Units_Near(Cell const & cell, int range) const
{
	std::vector<FootClass *> units;
	int const first = Region_At(cell.X - range, cell.Y - range);
	int const last = Region_At(cell.X + range, cell.Y + range);

	for (int y = first / REGIONS_W; y <= last / REGIONS_W; y++) {
		for (int x = first % REGIONS_W; x <= last % REGIONS_W; x++) {
			int const region = x + y * REGIONS_W;
			for (FootClass * foot : Regions[region]) {
				assert(foot->AirRegion == region);
				assert(Region_At(foot->PositionCell.X, foot->PositionCell.Y) == region);
				units.push_back(foot);
			}
		}
	}
	return(units);
}


void AircraftTrackerClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(Regions);
}
