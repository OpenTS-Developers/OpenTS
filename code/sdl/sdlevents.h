/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "windowevent.hh"

#include <vector>

union SDL_Event;


void Window_Events_From_SDL(SDL_Event const & sdlevent, float pixeldensity, int modifiers, std::vector<WindowEvent> & events);
