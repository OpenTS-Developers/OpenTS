/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


enum ExitResultType {
	EXIT_FAILED = 0,	// The object can't leave, so its production is canceled.
	EXIT_BLOCKED = 1,	// Try again later.
	EXIT_LEFT = 2
};
