/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "land.hh"


// Is a vehicle here low enough over open water to be drawn with its water model? The height and
// the level height are both in leptons.
constexpr bool Is_On_Water_Surface(LandType land, bool on_bridge, int height_agl, int level_height)
{
	return(land == LAND_WATER && !on_bridge && height_agl < level_height);
}


enum BodyModelType {
	BODY_MODEL_NORMAL,
	BODY_MODEL_WATER,
	BODY_MODEL_NO_SPAWN,
};


// Which body a vehicle is drawn with. An alternate that did not load is never chosen, and the water
// model comes before the one for a spawner with no aircraft aboard.
constexpr BodyModelType Choose_Body_Model(bool has_water_model, bool on_water, bool has_no_spawn_model, bool no_aircraft_aboard)
{
	if (has_water_model && on_water) {
		return(BODY_MODEL_WATER);
	}
	if (has_no_spawn_model && no_aircraft_aboard) {
		return(BODY_MODEL_NO_SPAWN);
	}
	return(BODY_MODEL_NORMAL);
}
