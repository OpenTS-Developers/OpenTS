/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "_map.h"
#include "always.h"
#include "ccini.h"
#include "cell.h"
#include "mapwpt.h"


#include "savestream.h"

#include "mapwpt.hh"
#include <algorithm>

std::vector<std::optional<MapWaypointClass>> MapWaypointClass::Waypoints(WAYPT_COUNT);
std::vector<WAYPOINT> MapWaypointClass::ActiveWaypointIds;

std::optional<MapWaypointClass> * MapWaypointClass::Find_Waypoint_Slot(WAYPOINT id)
{
	if (id < 0 || id >= WAYPT_COUNT) {
		return nullptr;
	}

	return &Waypoints[id];
}

std::size_t MapWaypointClass::Active_Waypoint_Count()
{
	return ActiveWaypointIds.size();
}

WAYPOINT MapWaypointClass::Get_Active_Waypoint_ID(std::size_t index) {
	if (index >= ActiveWaypointIds.size()) {
		return -1;
	}

	return ActiveWaypointIds[index];
}

void MapWaypointClass::Clear_All_Waypoints()
{
	for (std::optional<MapWaypointClass> & waypoint : Waypoints) {
		waypoint.reset();
	}

	ActiveWaypointIds.clear();
}


void MapWaypointClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(ID);
	stream.Serialize(Position);
}


void MapWaypointClass::Serialize_All_Waypoints(SaveStreamClass & stream)
{
	int count = static_cast<int>(ActiveWaypointIds.size());
	stream.Serialize(count);

	if (stream.Is_Loading()) {
		if (count < 0 || static_cast<std::size_t>(count) > Waypoints.size()) {
			stream.Fail();
			return;
		}

		Clear_All_Waypoints();

		for (int i = 0; i < count; ++i) {
			MapWaypointClass waypoint;
			waypoint.Serialize(stream);

			if (stream.Was_Error() || Add_Waypoint(waypoint.ID, waypoint.Position) == nullptr) {
				stream.Fail();
				return;
			}
		}
	} else {
		for (WAYPOINT id : ActiveWaypointIds) {
			MapWaypointClass & waypoint = Get_Waypoint_With_Assertions(id);
			waypoint.Serialize(stream);
		}
	}
}


MapWaypointClass * MapWaypointClass::Add_Waypoint(WAYPOINT id, Cell const & position)
{
	auto * slot = Find_Waypoint_Slot(id);

	if (slot == nullptr || slot->has_value()) {
		return nullptr;
	}

	slot->emplace(id, position);
	ActiveWaypointIds.push_back(id);

	return &slot->value();
}

MapWaypointClass * MapWaypointClass::Get_Waypoint(WAYPOINT id)
{
	auto * slot = Find_Waypoint_Slot(id);

	if (slot == nullptr || !slot->has_value()) {
		return nullptr;
	}

	return &slot->value();
}

MapWaypointClass & MapWaypointClass::Get_Waypoint_With_Assertions(WAYPOINT id)
{
	assert(id >= 0);
	assert(id < WAYPT_COUNT);

	MapWaypointClass * waypoint = MapWaypointClass::Get_Waypoint(id);

	assert(waypoint != nullptr);

	return *waypoint;
}


bool MapWaypointClass::Delete_Waypoint(WAYPOINT id)
{
	auto * slot = Find_Waypoint_Slot(id);

	if (slot == nullptr || !slot->has_value()) {
		return false;
	}

	slot->reset();

	auto active_id = std::ranges::find(ActiveWaypointIds, id);
	if (active_id != ActiveWaypointIds.end()) {
		ActiveWaypointIds.erase(active_id);
	}

	return true;
}


/// <summary>
/// Converts a waypoint number into its display name.
/// This routine builds the letter label that the scenario data and the map editor use to
/// identify a waypoint -- "A" through "Z", followed by multi-letter labels beyond that.
/// </summary>
/// <param name="wp">The waypoint number to convert, or -1 for no waypoint.</param>
/// <returns>Returns with a pointer to the name, or an empty string if there is no
/// waypoint.</returns>
/// <remarks>The name is built in a shared buffer, so copy it before calling this routine
/// again.</remarks>
const char * MapWaypointClass::Waypoint_To_Name(WAYPOINT wp)
{
	enum {
		CHAR_COUNT = 26
	};

	static char buffer[8] {'\0'};

	if (wp < 0) {
		buffer[0] = '\0';
		return buffer;
	}

	++wp;
	int pos = 7;

	while (wp > 0) {
		--pos;
		char m = wp % CHAR_COUNT;
		if (m == 0) m = CHAR_COUNT;
		buffer[pos] = m + '@'; // '@' = 'A' - 1
		wp = (wp - m) / CHAR_COUNT;
	}

	return (buffer + pos);
}


/// <summary>
/// Converts a waypoint name back into a waypoint number.
/// This is the counterpart of Waypoint_To_Name and is used when reading waypoint labels
/// out of the scenario data.
/// </summary>
/// <param name="string">The waypoint name to convert.</param>
/// <returns>Returns with the waypoint number. Otherwise, -1 is returned if the text is not
/// a waypoint label at all.</returns>
WAYPOINT MapWaypointClass::Waypoint_From_Name(const char * string)
{
	enum {
		CHAR_COUNT = 26
	};

	int n = 0;
	int len = strlen(string);

	for (int i = len - 1, j = 1; i >= 0; i--, j *= CHAR_COUNT) {
		int c = toupper((unsigned char)string[i]);
		if (c < 'A' || c > 'Z') return -1;

		n += (c - '@') * j; // '@' = 'A' - 1
		if (n > WAYPT_COUNT) return -1;
	}

	return (n - 1);
}


Cell MapWaypointClass::Cell_From_INI_Value(int value)
{
	return Cell(value % 1000, value / 1000);
}


MapWaypointClass::MapWaypointClass() : ID(0), Position() {}

MapWaypointClass::MapWaypointClass(WAYPOINT id, Cell const & position) : ID(id), Position(position) {}



int MapWaypointClass::To_INI_Value() const
{
	return Position.Y * 1000 + Position.X;
}
