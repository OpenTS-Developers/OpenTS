/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


// Which targets outside its own movement zone a unit considers when it looks for one without a
// range limit, as in hunt and team attack missions.
enum TargetZoneScanType {
	TZST_SAME,		// Only targets in its own zone.
	TZST_INRANGE,	// Also targets its weapon reaches from a cell of its own zone.
	TZST_ANY,		// Targets in any zone.

	TZST_COUNT
};
