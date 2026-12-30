/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


enum RampType
{
	RAMP_NONE = 0,

	RAMP_WEST = 1,	// The eastern side is higher.
	RAMP_NORTH = 2,	// The southern side is higher.
	RAMP_EAST = 3,	// The western side is higher.
	RAMP_SOUTH = 4,	// The northern side is higher.

	// Only the opposite corner is raised.
	RAMP_CORNER_NW = 5,
	RAMP_CORNER_NE = 6,
	RAMP_CORNER_SE = 7,
	RAMP_CORNER_SW = 8,

	// Only this corner is low.
	RAMP_MID_NW = 9,
	RAMP_MID_NE = 10,
	RAMP_MID_SE = 11,
	RAMP_MID_SW = 12,

	// The opposite corner is two levels higher than this one.
	RAMP_STEEP_NW = 13,
	RAMP_STEEP_NE = 14,
	RAMP_STEEP_SE = 15,
	RAMP_STEEP_SW = 16,

	// Two slopes that meet in the middle. The height is half a level everywhere on these cells.
	RAMP_DOUBLE_UP_SW_NE = 17,
	RAMP_DOUBLE_DOWN_SW_NE = 18,
	RAMP_DOUBLE_UP_NW_SE = 19,
	RAMP_DOUBLE_DOWN_NW_SE = 20,

	RAMP_COUNT
};
