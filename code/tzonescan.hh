/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


enum TargetZoneScanType {
	TZST_SAME,		// Only targets in the zone of the unit.
	TZST_INRANGE,	// Others too, if the unit can get within weapon range.
	TZST_ANY,		// Targets in all zones.

	TZST_COUNT
};
