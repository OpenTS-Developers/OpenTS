/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "globals.h"


class ScenarioInitScope
{
	public:
		ScenarioInitScope(void) {ScenarioInit++;}
		~ScenarioInitScope(void) {ScenarioInit--;}
		ScenarioInitScope(ScenarioInitScope const &) = delete;
		ScenarioInitScope & operator=(ScenarioInitScope const &) = delete;
};
