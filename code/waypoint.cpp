/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "waypoint.h"
#include "waypoint.hh"

#include "crc.h"
#include "savestream.h"
#include "sun.h"
#include "tracker.h"
#include "vector.h"


DynamicVectorClass<WaypointPathClass *> WaypointPaths;


/// <summary>
/// Constructs a waypoint at the map origin.
/// The location is expected to be supplied later, either by the editing routines or by the
/// load process.
/// </summary>
WaypointClass::WaypointClass(void) :
	Location(0,0,0)
{

}


WaypointClass::WaypointClass(Coord const & coord) :
	Location(coord)
{

}


WaypointClass::~WaypointClass(void)
{

}


WaypointPathClass::WaypointPathClass(void) :
	BASECLASS(),
	CurrentWaypoint(-1),
	Waypoints()
{
	WaypointPaths.Add(this);
}


WaypointPathClass::WaypointPathClass(int index) :
	BASECLASS(),
	CurrentWaypoint(-1),
	Waypoints()
{
	if (index >= 0 && index < 12) {
		WaypointPaths.Add(this);
	}
}


WaypointPathClass::~WaypointPathClass(void)
{
	Detach_This_From_All(this);
	WaypointPaths.Delete(this);
}


WaypointClass * WaypointPathClass::Get_Waypoint(int index)
{
	if (index >= 0 && index < Waypoints.Count()) {
		return(&Waypoints[index]);
	}
	return(NULL);
}


/// <summary>
/// Returns true even if nothing was added because the path is a loop.
/// </summary>
bool WaypointPathClass::Add_Waypoint(Coord const & coord)
{
	Coord snapped = coord.As_Cell().As_Coord();
	snapped.Z = coord.Z;
	if (CurrentWaypoint == -1) {
		Waypoints.Add(WaypointClass(snapped));
	}
	return(true);
}


/// <summary>
/// Makes the path a loop that continues at this waypoint. Returns false if the cell has none.
/// </summary>
bool WaypointPathClass::Select_Waypoint(Coord const & coord)
{
	for (int i = 0; i < Waypoints.Count(); i++) {
		if (Waypoints[i].Location.As_Cell() == coord.As_Cell()) {
			CurrentWaypoint = i;
			return(true);
		}
	}
	return(false);
}


void WaypointPathClass::Replace_Waypoint(int index, Coord const & coord)
{
	WaypointClass * wp = Get_Waypoint(index);
	if (wp != NULL) {
		wp->Location = coord;
	}
}


void WaypointPathClass::Delete_Waypoint(int index)
{
	if (index >= 0 && index < Waypoints.Count()) {
		if (index == Waypoints.Count() - 1) {
			CurrentWaypoint = -1;
		} else if (index < CurrentWaypoint) {
			CurrentWaypoint--;
		}
		Waypoints.Delete_Index(index);
	}
}


WaypointClass * WaypointPathClass::Get_Next_Waypoint(WaypointClass * wp)
{
	int index = Waypoints.ID(wp) + 1;
	if (CurrentWaypoint != -1 && index == Waypoints.Count()) {
		index = CurrentWaypoint;
	}
	return(Get_Waypoint(index));
}


void WaypointPathClass::Clear(void)
{
	Waypoints.Clear();
	CurrentWaypoint = -1;
}


void WaypointPathClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
}


ClassID WaypointPathClass::Class_ID(void) const
{
	return(ClassID_WaypointPath);
}


void WaypointPathClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(CurrentWaypoint);
	stream.Serialize(Waypoints);
}


RTTIType WaypointPathClass::Fetch_RTTI(void) const
{
	return(RTTI_WAYPOINT);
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
const char * Waypoint_To_Name(WAYPOINT wp)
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
WAYPOINT Waypoint_From_Name(const char * string)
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
