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

// Per-pixel depth offsets that RLE_Blit subtracts from a shape's base depth; a larger offset
// draws nearer the viewer.
class DepthShapeClass
{
	public:
		virtual ~DepthShapeClass(void) = default;

		virtual short const * Row(int x, int y, int count, short * scratch) = 0;
};


// One raw frame of an 8-bit depth SHP, such as a slope depth shape.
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


// The depth shape every building draws against.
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

// Where the north corner of a one-cell building reads BuildingDepthShape: one cell's on-screen
// height above the tip under its south corner. sun.h names that height CELL_PIXEL_W.
inline constexpr Point2D BUILDING_DEPTH_NORTH_CORNER(0, -CELL_PIXEL_W);
