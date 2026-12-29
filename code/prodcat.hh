/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


enum ProdCategoryType {
	PRODCAT_NONE = -1,
	PRODCAT_DEFAULT,
	PRODCAT_NAVAL,
	PRODCAT_DEFENSE,

	PRODCAT_BUILTIN_COUNT,
	PRODCAT_MAX = 16,	// Categories are stored as bits in 16-bit masks.
	PRODCAT_FIRST = 0
};
