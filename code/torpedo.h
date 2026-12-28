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


// What stops a Torpedo=yes projectile in the cell it has reached.
enum TorpedoStopType {
	TORPEDO_STOP_NONE,
	TORPEDO_STOP_SHORE,
	TORPEDO_STOP_BRIDGE,
	TORPEDO_STOP_OBJECT,
};


// Unlike Is_Surface_Land, this leaves out beach.
constexpr bool Is_Torpedo_Water(LandType land)
{
	return(land == LAND_WATER);
}


// Returns whether a torpedo may be fired at a target in a cell of this land type.
constexpr bool May_Torpedo_Fire_At(LandType land, bool on_bridge)
{
	return(Is_Torpedo_Water(land) && !on_bridge);
}


// Returns whether an object in the torpedo's cell sets it off. A friendly object does so only when
// it is the torpedo's target.
constexpr bool Is_Torpedo_Obstacle(bool is_target, bool is_friendly, bool in_air)
{
	return(!in_air && (is_target || !is_friendly));
}


// A torpedo passes under a bridge whose cell is water.
constexpr TorpedoStopType Torpedo_Stop(LandType land, bool under_bridge, bool has_obstacle)
{
	if (!Is_Torpedo_Water(land)) {
		return(under_bridge ? TORPEDO_STOP_BRIDGE : TORPEDO_STOP_SHORE);
	}
	return(has_obstacle ? TORPEDO_STOP_OBJECT : TORPEDO_STOP_NONE);
}
