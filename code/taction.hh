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

enum TActionType {
	TACTION_NONE,

	TACTION_WIN,							// player wins!
	TACTION_LOSE,							// player loses.
	TACTION_BEGIN_PRODUCTION,				// computer begins factory production.
	TACTION_CREATE_TEAM,					// computer creates a certain type of team
	TACTION_DESTROY_TEAM,					// Disband all teams of the given type. The units stay alive.
	TACTION_ALL_HUNT,						// all enemy units go into hunt mode (teams destroyed).
	// TACTION_ALL_HUNT is for the units of the given house.
	TACTION_REINFORCEMENTS,					// player gets reinforcements (house that gets them is determined by the Reinforcement instance)
	TACTION_DZ,								// Deploy drop zone smoke.
	TACTION_FIRE_SALE,						// Sell all buildings and go on rampage.
	TACTION_PLAY_MOVIE,						// Play movie (temporarily suspend game).
	TACTION_TEXT_TRIGGER,					// Triggers a text message display.
	TACTION_DESTROY_TRIGGER,				// Destroy specified trigger.
	TACTION_AUTOCREATE,						// Computer to autocreate teams.
	TACTION_CHANGE_HOUSE,					// All objects with this trigger go to the given house.
	TACTION_ALLOWWIN,						// Allows winning if triggered.

	TACTION_REVEAL_ALL,						// Reveal the entire map.
	TACTION_REVEAL_SOME,					// Reveal map around cell #.
	TACTION_REVEAL_ZONE,					// Reveal all of specified zone.
	// TACTION_REVEAL_ZONE reveals the zone of a waypoint.
	TACTION_PLAY_SOUND,						// Play sound effect.
	TACTION_PLAY_MUSIC,						// Play musical score.
	TACTION_PLAY_SPEECH,					// Play EVA speech.
	TACTION_FORCE_TRIGGER,					// Force trigger to activate.
	TACTION_START_TIMER,					// Start mission timer.
	TACTION_STOP_TIMER,						// Stop mission timer.
	TACTION_ADD_TIMER,						// Increase mission timer time.
	TACTION_SUB_TIMER,						// Decrease mission timer time.
	TACTION_SET_TIMER,						// Set and start the mission timer.
	TACTION_SET_GLOBAL,						// Set global variable.
	TACTION_CLEAR_GLOBAL,					// Clear global variable.
	TACTION_BASE_BUILDING,					// Automated base building.
	TACTION_CREEP_SHADOW,					// Shadow grows back one 'step'.

	TACTION_DESTROY_OBJECT,					// Destroys the building this trigger is attached to.
	TACTION_1_SPECIAL,						// Add a one-time special weapon ability to house.
	TACTION_FULL_SPECIAL,					// Add a repeating special weapon ability to house.

	TACTION_PREFERRED_TARGET,				// Designates preferred target for house.

	TACTION_ALL_CHANGE_HOUSE,			// Everything of this house goes to the given house.
	TACTION_MAKE_ALLY,					// Both houses ally with each other.
	TACTION_MAKE_ENEMY,					// Both houses declare war on each other.
	TACTION_CHANGE_ZOOM,				// Does nothing.
	TACTION_RESIZE_PLAYER_VIEW,			// Change the playable area of the map.
	TACTION_PLAY_ANIM,					// Play an animation at a waypoint.
	TACTION_DO_EXPLOSION,				// Explosion of the given weapon at a waypoint.
	TACTION_METEOR_IMPACT,				// Create the given voxel animation at a waypoint.
	TACTION_ION_STORM_START,			// Duration in seconds.
	TACTION_ION_STORM_STOP,				// Stop the ion storm in progress.
	TACTION_LOCK_INPUT,					// Disable user input.
	TACTION_UNLOCK_INPUT,				// Enable user input.
	TACTION_CENTER_VIEWPOINT,			// Scroll to a waypoint at the given speed.
	TACTION_ZOOM_IN,					// Zoom in by ZoomInFactor and ignore input until zoomed out.
	TACTION_ZOOM_OUT,					// Zoom the tactical map out.
	TACTION_RESHROUD,					// Reshroud the entire map.
	TACTION_CHANGE_SPOTLIGHT_BEHAVIOR,	// For all buildings with this trigger.
	TACTION_ENABLE_TRIGGER,				// Only if the trigger is enabled at the current difficulty.
	TACTION_DISABLE_TRIGGER,			// Disable the specified trigger.
	TACTION_RADAR_EVENT,				// At a waypoint.
	TACTION_SET_LOCAL,					// Set a local variable to true.
	TACTION_CLEAR_LOCAL,				// Set a local variable to false.
	TACTION_METEOR_SHOWER,				// Meteors around a waypoint.
	TACTION_REDUCE_TIBERIUM,			// At a waypoint.
	TACTION_SELL_ATTACHED,				// Sell all buildings with this trigger.
	TACTION_TURN_OFF_ATTACHED,			// Turn off the power of all buildings with this trigger.
	TACTION_TURN_ON_ATTACHED,			// Turn it on again.
	TACTION_DAMAGE,						// 100 damage at a waypoint and four times around it.
	TACTION_LIGHT_SMALL,				// Flash of light at a waypoint, without damage.
	TACTION_LIGHT_MEDIUM,				// Medium light flash at location.
	TACTION_LIGHT_LARGE,				// Large light flash at location.
	TACTION_ANNOUNCE_WIN,				// The player wins without the usual delay.
	TACTION_ANNOUNCE_LOSE,				// The player loses without the usual delay.
	TACTION_FORCE_END,					// The player wins, unless the mission is already won or lost.
	TACTION_DESTROY_TAG,				// Delete a tag and all of its triggers.
	TACTION_SET_AMBIENT_STEP,			// Same as AmbientChangeStep. 1 is 100 percent of light.
	TACTION_SET_AMBIENT_RATE,			// Same as AmbientChangeRate. In minutes between two steps.
	TACTION_SET_AMBIENT_LIGHT,			// Fade to this level, in percent.
	TACTION_BEGIN_AI_TRIGGERS,			// For the given house.
	TACTION_STOP_AI_TRIGGERS,			// For the given house.
	TACTION_SET_AI_TRIGGER_TEAM_RATIO,	// Chance in percent that an AI trigger chooses the next team.
	TACTION_SET_TEAM_AIRCRAFT_RATIO,	// Unused. The game only stores the value.
	TACTION_SET_TEAM_INFANTRY_RATIO,	// Unused.
	TACTION_SET_TEAM_UNIT_RATIO,		// Unused.
	TACTION_REINFORCEMENTS_SPECIAL,		// Reinforcements that arrive at the given waypoint.
	TACTION_WAKEUP_SELF,				// Units with this trigger in Sleep or Harmless go to Guard.
	TACTION_WAKEUP_ALL_SLEEP,			// Only for units of other houses.
	TACTION_WAKEUP_ALL_HARMLESS,		// Only for units of this house.
	TACTION_WAKEUP_GROUP,				// Units of all houses in the given group.
	TACTION_VEIN_GROWTH,				// Turn growth on or off.
	TACTION_TIB_GROWTH,					// Control if Tiberium grows or not.
	TACTION_ICE_GROWTH,					// Control if ice grows or not.
	TACTION_PARTICLE_ANIM,				// Create a particle system at a waypoint.
	TACTION_REMOVE_PARTICLE_ANIM,		// Delete all particle systems in the cell of a waypoint.
	TACTION_ION_LIGHTNING_STRIKE,		// One lightning strike at a waypoint.
	TACTION_GO_BERZERK,					// For all infantry with this trigger.
	TACTION_ACTIVATE_FIRESTORM,			// Turn on house's firestorm defense.
	TACTION_DEACTIVATE_FIRESTORM,		// Turn off house's firestorm defense.
	TACTION_ION_CANNON,					// At a waypoint.
	TACTION_MULTI_MISSILE,				// MultiLauncher at a waypoint, from the nearest map edge.
	TACTION_CHEM_MISSILE,				// The same with ChemLauncher.
	TACTION_TOGGLE_TRAIN_CARGO,			// Change whether destroyed train cars leave a crate.
	TACTION_PLAY_SOUND_RANDOM,			// At a random waypoint.
	TACTION_PLAY_SOUND_AT,				// At a waypoint.
	TACTION_PLAY_INGAME_MOVIE,			// The game continues during the movie.
	TACTION_FLASH_TEAM,					// For the given number of frames.
	TACTION_DISABLE_SPEECH,				// Turn off EVA.
	TACTION_ENABLE_SPEECH,				// Turn on EVA.
	TACTION_SET_GROUP_ID,				// Only for the object that caused the event.
	TACTION_TALK_BUBBLE,				// Over a unit of the team. Without a team, remove the bubble.
	TACTION_GIVE_CREDITS,				// A negative amount takes credits away.
	TACTION_ENABLE_SHORT_GAME,			// Turn the short game rule on.
	TACTION_DISABLE_SHORT_GAME,			// Turn the short game rule off.
	TACTION_CREATE_BUILDING_AT,			// At a waypoint.
	TACTION_HOUSE_DESTROY_ALL,			// Destroy everything of the house. It is then defeated.
	TACTION_MAKE_ELITE,					// For all objects with this trigger.
	TACTION_ENABLE_ALLY_REVEAL,			// Same as AllyReveal.
	TACTION_DISABLE_ALLY_REVEAL,		// Stop allies seeing what each other reveals.
	TACTION_CREATE_AUTOSAVE,			// Save the game once the frame has finished.
	TACTION_DELETE_OBJECT,				// Remove all objects with this trigger, without explosions.
	TACTION_ALL_ASSIGN_MISSION,			// For all units of this house.
	TACTION_MAKE_ALLY_ONE_WAY,			// Ally with a house without the reverse alliance.
	TACTION_MAKE_ENEMY_ONE_WAY,			// If they are allies, the other house ends the alliance too.

	TACTION_COUNT,
	TACTION_FIRST=0
};

inline TActionType operator++(TActionType & val)
{
	val = TActionType(int(val) + 1);
	assert(val >= TACTION_FIRST && val <= TACTION_COUNT);
	return(val);
}
