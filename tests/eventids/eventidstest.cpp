/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include <cassert>
#include <cstdio>

#include "tevent.hh"

static_assert(TEVENT_LIMPED == 55, "the stock event set ends at 55");
static_assert(TEVENT_COMPARE_GLOBAL_WITH_CONSTANT == 56, "Vinifera's events start at 56");
static_assert(TEVENT_COMPARE_LOCAL_WITH_CONSTANT == 68, "Vinifera's local comparisons start at 68");
static_assert(TEVENT_BUILDING_DOES_NOT_EXIST == 80, "Vinifera's events end at 80");
static_assert(TEVENT_NAVAL_UNITS_DESTROYED == 81, "Destroyed, Units, Naval is 81, after Vinifera's 56 to 80");
static_assert(TEVENT_LAND_UNITS_DESTROYED == 82, "Destroyed, Units, Land is 82");
static_assert(TEVENT_COUNT == 83, "no event follows Destroyed, Units, Land");


int main(void)
{
	std::printf("%-64s %s\n", "stock, Vinifera and extended trigger event numbers are pinned", "ok");
	return 0;
}
