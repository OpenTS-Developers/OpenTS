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


// The ring is made of the cells around a foundation. Its cells are numbered clockwise from the
// northwest corner and are relative to the top left cell of the building.
constexpr int Footprint_Ring_Count(int width, int height)
{
	return(2 * width + 2 * height + 4);
}


constexpr Point2D Footprint_Ring_Cell(int width, int height, int index)
{
	int const count = Footprint_Ring_Count(width, height);
	index %= count;
	if (index < 0) {
		index += count;
	}

	if (index < width + 2) {
		return {index - 1, -1};
	}
	index -= width + 2;

	if (index < height + 1) {
		return {width, index};
	}
	index -= height + 1;

	if (index < width + 1) {
		return {width - 1 - index, height};
	}
	index -= width + 1;

	return {-1, height - 1 - index};
}


constexpr int Footprint_Ring_Nearest(int width, int height, Point2D const & target)
{
	int const count = Footprint_Ring_Count(width, height);
	int best = 0;
	int bestdistance = -1;
	for (int index = 0; index < count; index++) {
		Point2D const cell = Footprint_Ring_Cell(width, height, index);
		int const dx = cell.X - target.X;
		int const dy = cell.Y - target.Y;
		int const distance = dx * dx + dy * dy;
		if (bestdistance < 0 || distance < bestdistance) {
			best = index;
			bestdistance = distance;
		}
	}
	return(best);
}


// For steps 0, 1, 2 and so on, returns the start and then cells further and further away on both
// sides.
constexpr int Footprint_Ring_Search_Index(int width, int height, int start, int step)
{
	int const count = Footprint_Ring_Count(width, height);
	int const offset = (step % 2 != 0) ? (step + 1) / 2 : -(step / 2);
	int index = (start + offset) % count;
	if (index < 0) {
		index += count;
	}
	return(index);
}
