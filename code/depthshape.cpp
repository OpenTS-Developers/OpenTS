/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "depthshape.h"

#include "rect.h"
#include "shapeset.h"

#include <algorithm>
#include <climits>

BuildingDepthShapeClass BuildingDepthShape;

namespace {

// The cache grows in steps of this many pixels, and a lookup that would make it hold more
// than BUILDING_CACHE_LIMIT offsets is computed directly instead.
int const BUILDING_CACHE_STEP = 64;
long long const BUILDING_CACHE_LIMIT = 8 * 1024 * 1024;

// Rows higher than this above the tip read as this row, which keeps every offset within a short.
int const BUILDING_HIGHEST_ROW = 3 * SHRT_MAX;


void Fill_Building_Side(short * row, int index, int step, int columns, int count, int above)
{
	int side = columns >> 1;
	int rise = (above - side) / 3;
	int rise_rest = (above - side) % 3;
	int fall = side / 3;
	int fall_rest = side % 3;
	int run = 2 - (columns & 1);

	while (count > 0) {
		if (side > above) {
			for (; count > 0; count--, index += step) {
				row[index] = 0;
			}
			return;
		}

		short const depth = short(rise - fall);
		for (int n = std::min(run, count); n > 0; n--, count--, index += step) {
			row[index] = depth;
		}

		run = 2;
		side++;
		if (rise_rest == 0) {
			rise--;
			rise_rest = 2;
		} else {
			rise_rest--;
		}
		if (++fall_rest == 3) {
			fall_rest = 0;
			fall++;
		}
	}
}


void Fill_Building_Row(int x, int y, int count, short * row)
{
	int const above = -y;
	if (above < 0) {
		std::fill_n(row, count, short(0));
		return;
	}

	long long const end = (long long)x + count;

	int const right = std::max(x, 0);
	if (right < end) {
		Fill_Building_Side(row, right - x, 1, right, int(end - right), above);
	}

	int const left = int(std::min(end - 1, -1LL));
	if (left >= x) {
		Fill_Building_Side(row, left - x, -1, -1 - left, left - x + 1, above);
	}
}


} // namespace


/// <summary>
/// Reads frame `frame` of `shapes`, which must be uncompressed. A missing shape set or frame
/// reads as zero everywhere.
/// </summary>
ShapeDepthShapeClass::ShapeDepthShapeClass(ShapeSet const * shapes, int frame) :
	Data(NULL),
	Width(0),
	Height(0),
	OffsetX(0),
	OffsetY(0)
{
	if (shapes != NULL) {
		Rect const rect = shapes->Get_Rect(frame);
		Data = (signed char const *)shapes->Get_Data(frame);
		Width = rect.Width;
		Height = rect.Height;
		OffsetX = rect.X;
		OffsetY = rect.Y;
	}
}


/// <summary>
/// Returns the depth offsets of columns `x` through `x + count - 1` of row `y`, written to
/// `scratch`, which must hold `count` values. Pixels outside the frame read zero.
/// </summary>
short const * ShapeDepthShapeClass::Row(int x, int y, int count, short * scratch)
{
	// The frame offset is added where a canvas-to-frame conversion would subtract it, as in
	// the original lookup.
	x += OffsetX;
	y += OffsetY;

	int const left = std::clamp(x, 0, std::max(Width, 0));
	int const right = std::clamp(x + count, left, std::max(Width, 0));
	if (Data == NULL || y < 0 || y >= Height || left >= right) {
		std::fill_n(scratch, count, short(0));
		return(scratch);
	}

	std::fill_n(scratch, left - x, short(0));
	signed char const * source = Data + y * Width;
	for (int column = left; column < right; column++) {
		scratch[column - x] = source[column];
	}
	std::fill_n(scratch + (right - x), x + count - right, short(0));
	return(scratch);
}


/// <summary>
/// Returns the building depth offsets of columns `x` through `x + count - 1` of row `y`,
/// where (0, 0) is the tip under the foundation's south corner and the centre line runs
/// between columns -1 and 0. The result is `scratch`, which must hold `count` values, or
/// cache storage that stays valid until the next call.
/// </summary>
/// <remarks>
/// With BUILDNGZ.SHP's column 144 and row 196 at (0, 0), the offsets equal that file's values
/// minus 39 wherever it has a pixel, except 176 pixels near its top that the file has one
/// lower. The depth keeps rising toward the top and falling toward the sides up to 98,301
/// pixels above the tip; higher rows read as that row. It is zero below the two front edges.
/// A lookup outside the cached area allocates while the cache grows.
/// </remarks>
short const * BuildingDepthShapeClass::Row(int x, int y, int count, short * scratch)
{
	if (count <= 0) {
		return(scratch);
	}

	if (y > 0) {
		std::fill_n(scratch, count, short(0));
		return(scratch);
	}

	y = std::max(y, -BUILDING_HIGHEST_ROW);
	if (!Covers(x, y, count) && !Grow(x, y, count)) {
		Fill_Building_Row(x, y, count, scratch);
		return(scratch);
	}

	int const width = 2 * HalfWidth;
	return(Cells.data() + (y - Top) * width + (x + HalfWidth));
}


bool BuildingDepthShapeClass::Covers(int x, int y, int count) const
{
	return(!Cells.empty() && y >= Top && x >= -HalfWidth && (long long)x + count <= HalfWidth);
}


bool BuildingDepthShapeClass::Grow(int x, int y, int count)
{
	// The cache stays symmetric about the centre line, so mirrored art needs no second step.
	long long const step = BUILDING_CACHE_STEP;
	long long const needed_half = std::max({(long long)HalfWidth, -(long long)x, (long long)x + count});
	long long const needed_rows = 1 - std::min(Cells.empty() ? 0LL : (long long)Top, (long long)y);
	if (needed_half > BUILDING_CACHE_LIMIT || needed_rows > BUILDING_CACHE_LIMIT) {
		return(false);
	}

	long long const half = (needed_half + step - 1) / step * step;
	long long const rows = (needed_rows + step - 1) / step * step;
	if (2 * half * rows > BUILDING_CACHE_LIMIT) {
		return(false);
	}

	int const width = int(2 * half);
	int const top = int(1 - rows);
	Cells.resize((size_t)width * (size_t)rows);
	for (int row = 0; row < rows; row++) {
		Fill_Building_Row(-int(half), top + row, width, Cells.data() + (size_t)row * width);
	}
	HalfWidth = int(half);
	Top = top;
	return(true);
}
