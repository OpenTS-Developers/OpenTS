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

#include "crc.h"
#include "savestream.h"
#include "sun.h"
#include "tracker.h"
#include "vector.h"


DynamicVectorClass<WaypointPathClass *> WaypointPaths;


/// <summary>
/// The result is overwritten by the next call.
/// </summary>
const char *Waypoint_To_Name(WAYPOINT wp)
{
	static char _string[4];

	if (wp == -1) {
		_string[0] = '\0';
		return(_string);
	}

	const int num_chars = ('Z' - 'A') + 1;

	if (wp < num_chars) {

		snprintf(_string, sizeof(_string), "%c", wp + 'A');
		return(_string);
	}

	snprintf(_string, sizeof(_string), "%c%c", (wp / num_chars) + ('A' - 1), (wp % num_chars) + 'A');
	return(_string);
}


/// <summary>
/// Returns -1 if the text doesn't start with a letter.
/// </summary>
WAYPOINT Waypoint_From_Name(const char *string)
{
	WAYPOINT wp = -1;

	const int num_chars = ('Z' - 'A') + 1;

	if (isalpha((unsigned char)string[0])) {

		wp = toupper((unsigned char)string[0]) - 'A';

		if (isalpha((unsigned char)string[1])) {
			wp = toupper((unsigned char)string[1]) + (wp * num_chars) - ('A' - num_chars);
		}
	}

	return(wp);
}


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
