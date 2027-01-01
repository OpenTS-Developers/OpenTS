/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include "house.hh"


constexpr int SPAWN_HOUSE_COUNT = 8;

int Spawn_House_Waypoint(char const * name);

int Spawn_House_Waypoint(HousesType house);

HousesType Spawn_House_Type(int spawn_waypoint);
char const * Spawn_House_Name(int spawn_waypoint);
