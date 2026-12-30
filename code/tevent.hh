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

#pragma once


/*
**	These are the trigger events that are checked for and if qualified, they will signal
**	a successful trigger event. This might result in the trigger action being performed.
*/
enum TEventType {
	TEVENT_NONE,

	TEVENT_PLAYER_ENTERED,					// player enters this square
	TEVENT_SPIED,							// Spied by.
	// TEVENT_SPIED never happens. Nothing in the game sends it.
	TEVENT_THIEVED,							// Thieved by (raided or stolen vehicle).
	TEVENT_DISCOVERED,						// player discovers this object
	TEVENT_HOUSE_DISCOVERED,				// House has been discovered.
	TEVENT_ATTACKED,						// player attacks this object
	TEVENT_DESTROYED,						// player destroys this object
	TEVENT_ANY,								// Any object event will cause the trigger.
	TEVENT_UNITS_DESTROYED,					// all house's units destroyed
	TEVENT_BUILDINGS_DESTROYED,				// all house's buildings destroyed
	TEVENT_ALL_DESTROYED,					// all house's units & buildings destroyed
	TEVENT_CREDITS,							// house reaches this many credits
	TEVENT_TIME,							// Scenario elapsed time from start.
	// TEVENT_TIME counts the seconds since the trigger was created, enabled or last sprung.
	TEVENT_MISSION_TIMER_EXPIRED,			// Pre expired mission timer.
	TEVENT_NBUILDINGS_DESTROYED,			// Number of buildings destroyed.
	TEVENT_NUNITS_DESTROYED,				// Number of units destroyed.
	TEVENT_NOFACTORIES,						// No factories left.
	TEVENT_EVAC_CIVILIAN,					// Civilian has been evacuated.
	TEVENT_BUILD,							// Specified building has been built.
	TEVENT_BUILD_UNIT,						// Specified unit has been built.
	TEVENT_BUILD_INFANTRY,					// Specified infantry has been built.
	TEVENT_BUILD_AIRCRAFT,					// Specified aircraft has been built.
	TEVENT_LEAVES_MAP,						// Specified team member leaves map.
	TEVENT_ENTERS_ZONE,						// Enters same zone as waypoint 'x'.
	// The zone is that of the tag's cell. The parameter is the house of the unit.
	TEVENT_CROSS_HORIZONTAL,				// Crosses horizontal trigger line.
	TEVENT_CROSS_VERTICAL,					// Crosses vertical trigger line.
	TEVENT_GLOBAL_SET,						// If specified global has been set.
	TEVENT_GLOBAL_CLEAR,					// If specified global has been cleared.
	TEVENT_DESTROYED_ANY_X,					// Same, but not if it entered a building or vehicle.
	TEVENT_LOW_POWER,						// When power drops below 100%.
	TEVENT_BRIDGE_DESTROYED,				// The tag is on a cell of the bridge.
	TEVENT_BUILDING_EXISTS,					// Check for building existing.
	TEVENT_SELECTED,						// Check if attached unit is selected
	TEVENT_NEAR_WAYPOINT,					// Within ComesNearWaypointDistance.
	TEVENT_ENEMY_IN_SPOTLIGHT,				// A persistent tag remembers this for good.
	TEVENT_LOCAL_SET,						// If specified local has been set.
	TEVENT_LOCAL_CLEAR,						// If specified local has been cleared.
	TEVENT_FIRST_DAMAGED,					// Attacked while at full health.
	TEVENT_ENTER_YELLOW,					// An attack brings the health below 50 percent.
	TEVENT_ENTER_RED,						// An attack brings the health below ConditionRed.
	TEVENT_FIRST_DAMAGED_ANY,				// Any damage while at full health.
	TEVENT_ENTER_YELLOW_ANY,				// Any damage brings the health below 50 percent.
	TEVENT_ENTER_RED_ANY,					// Any damage brings the health below ConditionRed.
	TEVENT_ATTACKED_BY,						// Attacked by the given house.
	TEVENT_AMBIENT_LESS_THAN,				// Ambient light is at this level or below, in percent.
	TEVENT_AMBIENT_GREATER_THAN,			// Ambient light is at this level or above, in percent.
	TEVENT_GAME_TIME,						// Seconds since the start of the scenario.
	TEVENT_DESTROYED_ANY,					// Destroyed by anything.
	TEVENT_PICKUP_CRATE,					// The object with this tag picks up a crate.
	TEVENT_PICKUP_CRATE_ANY,				// Any unit picks up a crate.
	TEVENT_RANDOM_TIME,						// Like TEVENT_TIME, but 50 to 150 percent of the given time.
	TEVENT_CREDITS_BELOW,					// The house has this many credits or fewer.
	TEVENT_PARALYZED,						// By an EMP or a web.
	TEVENT_ENEMY_IN_SPOTLIGHT_REPEATING,	// The same, but a persistent tag doesn't remember it.
	TEVENT_LIMPED,							// A limpet drone has attached itself.

	// The events of Vinifera, up to TEVENT_LOCAL_LESS_THAN_LOCAL. They aren't implemented here and
	// always count as true.
	TEVENT_COMPARE_GLOBAL_WITH_CONSTANT,
	TEVENT_COMPARE_GLOBAL_WITH_GLOBAL,
	TEVENT_COMPARE_GLOBAL_WITH_LOCAL,
	TEVENT_GLOBAL_EQUALS_CONSTANT,
	TEVENT_GLOBAL_EQUALS_GLOBAL,
	TEVENT_GLOBAL_EQUALS_LOCAL,
	TEVENT_GLOBAL_GREATER_THAN_CONSTANT,
	TEVENT_GLOBAL_GREATER_THAN_GLOBAL,
	TEVENT_GLOBAL_GREATER_THAN_LOCAL,
	TEVENT_GLOBAL_LESS_THAN_CONSTANT,
	TEVENT_GLOBAL_LESS_THAN_GLOBAL,
	TEVENT_GLOBAL_LESS_THAN_LOCAL,
	TEVENT_COMPARE_LOCAL_WITH_CONSTANT,
	TEVENT_COMPARE_LOCAL_WITH_GLOBAL,
	TEVENT_COMPARE_LOCAL_WITH_LOCAL,
	TEVENT_LOCAL_EQUALS_CONSTANT,
	TEVENT_LOCAL_EQUALS_GLOBAL,
	TEVENT_LOCAL_EQUALS_LOCAL,
	TEVENT_LOCAL_GREATER_THAN_CONSTANT,
	TEVENT_LOCAL_GREATER_THAN_GLOBAL,
	TEVENT_LOCAL_GREATER_THAN_LOCAL,
	TEVENT_LOCAL_LESS_THAN_CONSTANT,
	TEVENT_LOCAL_LESS_THAN_GLOBAL,
	TEVENT_LOCAL_LESS_THAN_LOCAL,

	TEVENT_BUILDING_NOT_EXISTS,
	TEVENT_NAVAL_UNITS_DESTROYED,	// All house's water-only vehicles destroyed
	TEVENT_LAND_UNITS_DESTROYED,	// All house's other vehicles and infantry destroyed

	TEVENT_COUNT,
	TEVENT_FIRST=0
};


inline TEventType operator++(TEventType & val)
{
	val = TEventType(int(val) + 1);
	assert(val >= TEVENT_FIRST && val <= TEVENT_COUNT);
	return(val);
}

