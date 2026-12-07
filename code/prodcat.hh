/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


// A production category splits one object kind into independent production queues.
enum ProdCategoryType {
	PRODCAT_DEFAULT,

	PRODCAT_COUNT,
	PRODCAT_FIRST = 0
};
