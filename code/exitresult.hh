/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


// BuildingClass::Exit_Object returns one of these as an int, so the values must stay 0, 1 and 2.
enum ExitResultType {
	EXIT_FAILED = 0,	// The object cannot leave, and trying again will not help.
	EXIT_BLOCKED = 1,	// The object cannot leave yet; try again later.
	EXIT_LEFT = 2		// The object left.
};
