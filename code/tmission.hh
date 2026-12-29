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
**	TeamMissionType: the various missions that a team can have.
*/
enum TeamMissionType {
	TMISSION_NONE=-1,

	TMISSION_ATTACK,						// Attack specified quarry type.
	TMISSION_ATT_WAYPT,						// Attack specified waypoint
	TMISSION_BERZERK,						// Infantry only.
	TMISSION_MOVE,							// moves to waypoint specified.
	TMISSION_MOVECELL,						// moves to cell # specified.
	TMISSION_GUARD,							// works like an infantry's guard mission
	// TMISSION_GUARD takes a number of seconds, TMISSION_LOOP a line number that starts at 1.
	TMISSION_LOOP,							// loop back to start of mission list
	TMISSION_WIN,							// The player wins, whoever owns the team.
	TMISSION_UNLOAD,						// Unload at current location.
	// TMISSION_UNLOAD takes an UnloadType, which says who leaves the team.
	TMISSION_DEPLOY,						// Deploy mobile building type.
	TMISSION_HOUND_DOG,						// Follow nearest friendly unit.
	TMISSION_DO,							// Do guard, sticky, area guard (mission sticks on this).
	TMISSION_SET_GLOBAL,					// Set global variable.
	TMISSION_IDLE_ANIM,						// Infantry only. 0 or 1 selects the animation.
	TMISSION_LOAD,							// Load onto transport member of team.
	TMISSION_SPY,							// Spy enter the building at specified waypoint
	TMISSION_PATROL,						// Move but look for enemies as well.
	TMISSION_SCRIPT,						// Index in ScriptTypes.
	TMISSION_TEAMCHANGE,					// Index in TeamTypes. The members join a new team.
	TMISSION_PANIC,							// All units in the team panic.
	TMISSION_CHANGE_HOUSE,					// All units in the team switch houses.
	TMISSION_SCATTER,						// Tell all units to scatter.
	TMISSION_GOTO_SHROUD,					// Move to the nearest shrouded cell.
	TMISSION_LOSE,							// The player loses, whoever owns the team.
	TMISSION_PLAY_SPEECH,					// Play the specified voice file.
	TMISSION_PLAY_SOUND,					// Play the specified sound file.
	TMISSION_PLAY_MOVIE,					// Play the specified movie file.
	TMISSION_PLAY_MUSIC,					// Play the specified theme.
	TMISSION_REDUCE_TIBERIUM,				// Reduce Tiberium around team members.
	TMISSION_BEGIN_PRODUCTION,				// For the house of the TeamType.
	TMISSION_FIRE_SALE,						// For the house of the TeamType. It sells everything and attacks.
	TMISSION_SELF_DESTRUCT,					// All team members self destruct.
	TMISSION_ION_STORM_START,				// Takes the duration in frames.
	TMISSION_ION_STORM_END,					// End the ion storm.
	TMISSION_CENTER_VIEWPOINT,				// Takes a scroll speed from 0 to 4.
	TMISSION_RESHROUD,						// For all players.
	TMISSION_REVEAL,						// For all players.
	TMISSION_DESTROY_MEMBERS,				// Removes them without an explosion.
	TMISSION_CLEAR_GLOBAL,					// Clear global variable.
	TMISSION_SET_LOCAL,						// Set local variable.
	TMISSION_CLEAR_LOCAL,					// Clear local variable.
	TMISSION_UNPANIC,						// All team members stop panicking.
	TMISSION_FORCE_FACING,					// Takes a FacingType.
	TMISSION_FULLY_LOADED,					// Wait until all transports are full.
	TMISSION_UNLOAD_TRUCK,					// Changes TRUCKB into TRUCKA.
	TMISSION_LOAD_TRUCK,					// Changes TRUCKA into TRUCKB.
	TMISSION_ATTACK_BUILDING_WITH_PROPERTY,	// Attack building type with specified property.
	TMISSION_MOVETO_BUILDING_WITH_PROPERTY,	// Move to building type with specified property.
	// The two above take a building type and a TargetPropertyType. See TeamMissionClass.
	TMISSION_SCOUT,			// Visit all houses that weren't scouted yet.
	TMISSION_SUCCESS,		// Raises the weight of the AI trigger.
	TMISSION_FLASH,			// Takes the duration in frames.
	TMISSION_PLAY_ANIM,		// Play anim over every team member.
	TMISSION_TALK_BUBBLE,	// Over the first member only. Takes a TalkType.

	TMISSION_COUNT,
	TMISSION_FIRST=0
};
