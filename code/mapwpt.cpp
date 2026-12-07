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


/// <summary>
/// Returns the optional waypoint class in the desired slot, unless it is out of range.
/// </summary>
std::optional<MapWaypointClass> * MapWaypointClass::Get_Waypoint_Slot(WAYPOINT id)
{
	if (id < 0 || id >= WAYPT_COUNT) {
		return nullptr;
	}

	return &Waypoints[id];
}


/// <summary>
/// Counts the waypoints placed on the map.
/// </summary>
/// <returns>Returns with the number of active waypoints.</returns>
std::size_t MapWaypointClass::Active_Waypoint_Count()
{
	return ActiveWaypointIds.size();
}


/// <summary>
/// Fetches an active waypoint ID by its position in the active waypoint list.
/// </summary>
/// <param name="index">The active-list index to fetch.</param>
/// <returns>Returns with the waypoint ID, or -1 if the index is outside the active list.</returns>
WAYPOINT MapWaypointClass::Get_Active_Waypoint_ID(std::size_t index) {
	if (index >= ActiveWaypointIds.size()) {
		return -1;
	}

	return ActiveWaypointIds[index];
}


/// <summary>
/// Removes every waypoint from the map waypoint collection.
/// </summary>
void MapWaypointClass::Clear_All_Waypoints()
{
	for (std::optional<MapWaypointClass> & waypoint : Waypoints) {
		waypoint.reset();
	}

	ActiveWaypointIds.clear();
}


/// <summary>
/// Carries all active waypoints to or from a save game stream.
/// During loading, the serialized collection replaces the current collection.</summary>
/// <param name="stream">The save stream carrying the waypoint collection.</param>
void MapWaypointClass::Serialize_All_Waypoints(SaveStreamClass & stream)
{
	int count = ActiveWaypointIds.size();
	stream.Serialize(count);

	if (stream.Is_Loading()) {
		if (count < 0 || count > Waypoints.size()) {
			stream.Fail();
			return;
		}

		Clear_All_Waypoints();

		for (int i = 0; i < count; ++i) {
			MapWaypointClass waypoint;
			waypoint.Serialize(stream);

			if (stream.Was_Error()) {
				stream.Fail();
				return;
			}

			auto added_waypoint = Add_Waypoint(waypoint.ID, waypoint.Position);

			if (added_waypoint == nullptr) {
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


/// <summary>
/// Adds a waypoint to the map waypoint collection.
/// </summary>
/// <param name="id">The waypoint ID to add.</param>
/// <param name="position">The cell occupied by the waypoint.</param>
/// <returns>Returns with the added waypoint, or nullptr if the ID is invalid or already active.</returns>
MapWaypointClass * MapWaypointClass::Add_Waypoint(WAYPOINT id, Cell const & position)
{
	auto * slot = Get_Waypoint_Slot(id);

	if (slot == nullptr || slot->has_value()) {
		return nullptr;
	}

	slot->emplace(id, position);
	ActiveWaypointIds.push_back(id);

	return &slot->value();
}


/// <summary>
/// Finds an active waypoint by ID.
/// </summary>
/// <param name="id">The waypoint ID to find.</param>
/// <returns>Returns with the waypoint, or nullptr if the ID is invalid or unused.</returns>
MapWaypointClass * MapWaypointClass::Get_Waypoint(WAYPOINT id)
{
	auto * slot = Get_Waypoint_Slot(id);

	if (slot == nullptr || !slot->has_value()) {
		return nullptr;
	}

	return &slot->value();
}


/// <summary>
/// Finds an active waypoint by ID and asserts that it exists.
/// </summary>
/// <param name="id">The waypoint ID to find.</param>
/// <returns>Returns with the existing waypoint.</returns>
MapWaypointClass & MapWaypointClass::Get_Waypoint_With_Assertions(WAYPOINT id)
{
	assert(id >= 0);
	assert(id < WAYPT_COUNT);

	MapWaypointClass * waypoint = MapWaypointClass::Get_Waypoint(id);

	assert(waypoint != nullptr);

	return *waypoint;
}


/// <summary>
/// Removes an active waypoint from the map waypoint collection.
/// </summary>
/// <param name="id">The waypoint ID to remove.</param>
/// <returns>Returns true if the waypoint was removed, or false if it was invalid or unused.</returns>
bool MapWaypointClass::Delete_Waypoint(WAYPOINT id)
{
	auto * slot = Get_Waypoint_Slot(id);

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


/// <summary>
/// Converts the integer cell representation used by scenario INI files into a cell.
/// </summary>
/// <param name="value">The encoded cell position.</param>
/// <returns>Returns the decoded cell position.</returns>
Cell MapWaypointClass::Cell_From_INI_Value(int value)
{
	return Cell(value % 1000, value / 1000);
}


MapWaypointClass::MapWaypointClass() : ID(0), Position() {}

MapWaypointClass::MapWaypointClass(WAYPOINT id, Cell const & position) : ID(id), Position(position) {}


/// <summary>
/// Carries one waypoint to or from a save game stream.
/// </summary>
/// <param name="stream">The save stream carrying the waypoint.</param>
void MapWaypointClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(ID);
	stream.Serialize(Position);
}


/// <summary>
/// Converts the waypoint position into the integer format used by scenario INI files.
/// </summary>
/// <returns>Returns the encoded cell position.</returns>
int MapWaypointClass::To_INI_Value() const
{
	return Position.Y * 1000 + Position.X;
}
