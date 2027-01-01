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


#define HOUSE_NAME_MAX	64

/**********************************************************************
**	The houses that can be played are listed here. Each has their own
**	personality and strengths.
*/
enum HousesType {
	HOUSE_NONE=-1,

	HOUSE_GOOD,					// Global Defense Initiative
	HOUSE_BAD,					// Brotherhood of Nod
	HOUSE_NEUTRAL,				// Civilians
	HOUSE_MUTANT,

	HOUSE_COUNT,
	HOUSE_FIRST=0,

	// The player at starting position 1 to 8. Maps and triggers can use both ranges.
	HOUSE_SPAWN_FIRST=50,
	HOUSE_SPAWN_LAST=57,
	HOUSE_PLAYER_AT_FIRST=4475,
	HOUSE_PLAYER_AT_LAST=4482
};


enum IncomeType {
	INCOME_NONE=-1,	// Not income, such as Tiberium moved out of a sold building.

	INCOME_HARVESTED,
	INCOME_BUILDING_CASH,		// ProduceCashAmount
	INCOME_BUILDING_STARTUP,	// ProduceCashStartup
	INCOME_SOLD_BUILDING,
	INCOME_SOLD_UPGRADE,
	INCOME_SOLD_UNIT,
	INCOME_REFUND_PRODUCTION,
	INCOME_REFUND_UNDEPLOY,		// The unit of a sold building couldn't be placed.
	INCOME_REFUND_FREE_UNIT,	// The free unit of a building couldn't be placed.
	INCOME_CRATE,
	INCOME_STOLEN_STORAGE,
	INCOME_STARTING_MULTIPLIER,	// MultiplayerAICreditMultipliers
	INCOME_STARTING_CARRY_OVER,
	INCOME_STARTING_FILL_SILOS,
	INCOME_TRIGGER,
	INCOME_DEBUG,

	INCOME_COUNT,
	INCOME_FIRST=0
};
