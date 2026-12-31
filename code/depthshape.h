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
#include "sun.h"

#include <vector>

class ShapeSet;

class DepthShapeClass
{
	public:
		virtual ~DepthShapeClass(void) = default;

		// Returns count depth offsets, in scratch or in a buffer that is valid until the next call.
		// A higher offset is nearer.
		virtual short const * Row(int x, int y, int count, short * scratch) = 0;
};


class ShapeDepthShapeClass final : public DepthShapeClass
{
	public:
		ShapeDepthShapeClass(ShapeSet const * shapes, int frame);

		virtual short const * Row(int x, int y, int count, short * scratch) override;

	private:
		signed char const * Data;
		int Width;
		int Height;
		int OffsetX;
		int OffsetY;
};


// Used for all buildings. x and y are 0 at the south corner of the building, and y is negative
// above it.
class BuildingDepthShapeClass final : public DepthShapeClass
{
	public:
		virtual short const * Row(int x, int y, int count, short * scratch) override;

	private:
		bool Covers(int x, int y, int count) const;
		bool Grow(int x, int y, int count);

		std::vector<short> Cells;
		int HalfWidth = 0;
		int Top = 0;
};

extern BuildingDepthShapeClass BuildingDepthShape;

// The north corner of a building with one cell. CELL_PIXEL_W is the height of a cell on the screen,
// despite the name.
inline constexpr Point2D BUILDING_DEPTH_NORTH_CORNER(0, -CELL_PIXEL_W);
