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


// Every target, object or map cell, is exactly one of these kinds. A projectile's AA=, AG=, AN=
// and AS= say which kinds a weapon may hit.
enum TargetKindType {
	TARGET_KIND_LAND,
	TARGET_KIND_SURFACE,
	TARGET_KIND_SUBMERGED,
	TARGET_KIND_AIR,
};


// Beach counts as water here, as it does in Red Alert 2.
constexpr bool Is_Surface_Land(LandType land)
{
	return(land == LAND_WATER || land == LAND_BEACH);
}
