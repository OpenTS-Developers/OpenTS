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
#include "mapwpt.hh"
#include "savestream.h"
#include "types.h"
#include <optional>
#include <vector>


class MapWaypointClass
{
	public:		
		MapWaypointClass();
		MapWaypointClass(WAYPOINT id, Cell const & position);

		bool operator==(const MapWaypointClass & that) const { return (ID == that.ID && Position == that.Position); }
		bool operator!=(const MapWaypointClass & that) const { return (ID != that.ID || Position != that.Position); }

		WAYPOINT ID;
		Cell Position;

		int To_INI_Value() const;

		// Carries the waypoint to or from a save game.
        void Serialize(SaveStreamClass & stream);

		static const char * Waypoint_To_Name(WAYPOINT wp);
		static WAYPOINT Waypoint_From_Name(const char * string);
		static Cell Cell_From_INI_Value(int value);
		
		static std::size_t Active_Waypoint_Count();
		static WAYPOINT Get_Active_Waypoint_ID(std::size_t index);

		static MapWaypointClass * Get_Waypoint(WAYPOINT id);
		static MapWaypointClass & Get_Waypoint_With_Assertions(WAYPOINT id);
		static MapWaypointClass * Add_Waypoint(WAYPOINT id, Cell const & position);
		static bool Delete_Waypoint(WAYPOINT id);
		static void Clear_All_Waypoints();

        static void Serialize_All_Waypoints(SaveStreamClass & stream);

	private:
		static std::vector<WAYPOINT> ActiveWaypointIds;
		static std::vector<std::optional<MapWaypointClass>> Waypoints;

		static std::optional<MapWaypointClass> * Find_Waypoint_Slot(WAYPOINT id);
};
