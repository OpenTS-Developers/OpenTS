/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "housestats.h"

#include <cassert>


std::size_t TypeCountersClass::Slot(RTTIType rtti)
{
	switch (rtti) {
		case RTTI_BUILDING:
			return(0);

		case RTTI_INFANTRY:
			return(1);

		case RTTI_UNIT:
			return(2);

		default:
			assert(rtti == RTTI_AIRCRAFT);
			return(3);
	}
}


/// <summary>
/// Includes the house's own objects.
/// </summary>
int HouseStatsClass::Total_Destroyed(RTTIType rtti, int type) const
{
	int total = 0;
	for (TypeCountersClass const & destroyed : Destroyed) {
		total += destroyed[rtti].Value(type);
	}
	return(total);
}
