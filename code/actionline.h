/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include "coord.h"

class AbstractClass;
class Surface;
struct UILineStyleType;


Coord Action_Line_Coord(AbstractClass const * target);

// dash_rate is in milliseconds per pixel. If it's 0, the dashes move with the frames of the game.
void Draw_Action_Line_Segment(Surface & surface, Coord const & start, Coord const & end, UILineStyleType const & style, int point_size, int dash_length, int dash_rate);
