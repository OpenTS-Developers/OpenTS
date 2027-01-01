/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

class ScenarioClass;

const char * Map_Selection(ScenarioClass * scenario);
const char * Map_Select_Advance(ScenarioClass * scenario, const char * map_name);
int Map_Select_Stage(ScenarioClass const * scenario);
