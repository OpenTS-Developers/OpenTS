/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "point.h"


bool Video_Scaling_Active(void);

void Window_Point_To_Game(Point2D & point);
void Game_Point_To_Window(Point2D & point);

void Clamp_To_Game(Point2D & point);
