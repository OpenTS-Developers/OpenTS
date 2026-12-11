/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the ring of cells around a factory footprint: its order, the cell nearest a target,
// and the outward search order a factory tries exit cells in.
//
// Needs no game data.

#include "exitring.h"

#include "doctest/doctest.h"

#include <vector>

namespace {

bool Touches_Footprint(Point2D const & cell, int width, int height)
{
	bool const outside = cell.X < 0 || cell.X >= width || cell.Y < 0 || cell.Y >= height;
	bool const near = cell.X >= -1 && cell.X <= width && cell.Y >= -1 && cell.Y <= height;
	return(outside && near);
}

}


TEST_CASE("the ring of a footprint lists every touching cell once, clockwise from the corner before the origin")
{
	int const sizes[][2] = {{1, 1}, {2, 2}, {3, 2}, {4, 3}, {1, 5}};
	for (auto const & size : sizes) {
		int const width = size[0];
		int const height = size[1];
		int const count = Footprint_Ring_Count(width, height);
		CHECK(count == (width + 2) * (height + 2) - width * height);

		std::vector<Point2D> seen;
		for (int index = 0; index < count; index++) {
			Point2D const cell = Footprint_Ring_Cell(width, height, index);
			CHECK_MESSAGE(Touches_Footprint(cell, width, height), "every ring cell touches the footprint");
			for (Point2D const & other : seen) {
				CHECK_MESSAGE(!(other == cell), "no ring cell repeats");
			}
			if (index > 0) {
				Point2D const & last = seen.back();
				int const step = (cell.X - last.X) * (cell.X - last.X) + (cell.Y - last.Y) * (cell.Y - last.Y);
				CHECK_MESSAGE(step == 1, "neighboring indices are neighboring cells");
			}
			seen.push_back(cell);
		}
	}

	CHECK(Footprint_Ring_Cell(2, 2, 0) == Point2D(-1, -1));
	CHECK(Footprint_Ring_Cell(2, 2, 3) == Point2D(2, -1));
	CHECK(Footprint_Ring_Cell(2, 2, 6) == Point2D(2, 2));
	CHECK(Footprint_Ring_Cell(2, 2, 9) == Point2D(-1, 2));
	CHECK(Footprint_Ring_Cell(2, 2, 11) == Point2D(-1, 0));
	CHECK_MESSAGE(Footprint_Ring_Cell(2, 2, 12) == Footprint_Ring_Cell(2, 2, 0), "an index past the end wraps");
	CHECK_MESSAGE(Footprint_Ring_Cell(2, 2, -1) == Footprint_Ring_Cell(2, 2, 11), "a negative index wraps");
}


TEST_CASE("the nearest ring cell to a target prefers the lower index on a tie")
{
	CHECK(Footprint_Ring_Nearest(2, 2, Point2D(10, 10)) == 6);
	CHECK(Footprint_Ring_Nearest(2, 2, Point2D(-10, -10)) == 0);
	CHECK(Footprint_Ring_Nearest(2, 2, Point2D(2, -1)) == 3);
	CHECK(Footprint_Ring_Nearest(4, 3, Point2D(4, 3)) == Footprint_Ring_Count(4, 3) / 2);

	// A target in the footprint's middle is one step from several ring cells.
	int const center = Footprint_Ring_Nearest(1, 1, Point2D(0, 0));
	CHECK(center == 1);
}


TEST_CASE("the exit search alternates outward from its start and visits each ring cell once")
{
	int const width = 3;
	int const height = 2;
	int const count = Footprint_Ring_Count(width, height);

	CHECK(Footprint_Ring_Search_Index(width, height, 5, 0) == 5);
	CHECK(Footprint_Ring_Search_Index(width, height, 5, 1) == 6);
	CHECK(Footprint_Ring_Search_Index(width, height, 5, 2) == 4);
	CHECK(Footprint_Ring_Search_Index(width, height, 5, 3) == 7);
	CHECK(Footprint_Ring_Search_Index(width, height, 0, 2) == count - 1);

	for (int start = 0; start < count; start++) {
		std::vector<bool> visited(count, false);
		for (int step = 0; step < count; step++) {
			int const index = Footprint_Ring_Search_Index(width, height, start, step);
			REQUIRE(index >= 0);
			REQUIRE(index < count);
			CHECK_MESSAGE(!visited[index], "no ring cell is tried twice");
			visited[index] = true;
		}
	}
}
