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
#include "sun.h"

#include <array>
#include <vector>

class FootClass;
class SaveStreamClass;


constexpr int AIR_REGION_NONE = -1;


// The map cells only list what is on the ground, so this lists the units in the air by position.
class AircraftTrackerClass
{
	public:
		void Track(FootClass * foot);
		void Untrack(FootClass * foot);
		void Clear(void);

		std::vector<FootClass *> Units_Near(Cell const & cell, int range) const;

		void Serialize(SaveStreamClass & stream);

	private:
		static constexpr int REGION_SIZE = 8;	// In cells.
		static constexpr int REGIONS_W = MAP_CELL_W / REGION_SIZE;
		static constexpr int REGIONS_H = MAP_CELL_H / REGION_SIZE;

		static int Region_At(int x, int y);

		std::array<std::vector<FootClass *>, REGIONS_W * REGIONS_H> Regions;
};


extern AircraftTrackerClass AircraftTracker;
