/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "abuffer.h"
#include "point.h"
#include "rect.h"
#include "xsurface.h"

#include "doctest/doctest.h"

ABuffer * AlphaBuffer;


static void Check_Line(Rect const & rect, Point2D point1, Point2D point2, Point2D const & clipped1, Point2D const & clipped2)
{
	CAPTURE(point1.X);
	CAPTURE(point1.Y);
	CAPTURE(point2.X);
	CAPTURE(point2.Y);
	CHECK(Clip_Line_To_Rect(point1, point2, rect));
	CHECK(point1 == clipped1);
	CHECK(point2 == clipped2);
}


TEST_CASE("lines are cut off at the edges, which belong to the rectangle")
{
	Rect const rect(0, 0, 640, 480);

	Check_Line(rect, Point2D(10, 20), Point2D(30, 40), Point2D(10, 20), Point2D(30, 40));
	Check_Line(rect, Point2D(-100, 50), Point2D(700, 50), Point2D(0, 50), Point2D(639, 50));
	Check_Line(rect, Point2D(50, 500), Point2D(50, -20), Point2D(50, 479), Point2D(50, 0));
	Check_Line(rect, Point2D(-10, -10), Point2D(1000, 1000), Point2D(0, 0), Point2D(479, 479));
	Check_Line(rect, Point2D(5, 5), Point2D(5, 5), Point2D(5, 5), Point2D(5, 5));
}


TEST_CASE("a line outside of the rectangle is left alone")
{
	Rect const rect(10, 10, 100, 50);
	Point2D point1(0, 0);
	Point2D point2(9, 200);

	CHECK_FALSE(Clip_Line_To_Rect(point1, point2, rect));
	CHECK(point1 == Point2D(0, 0));
	CHECK(point2 == Point2D(9, 200));
}


// These lines used to hang.
TEST_CASE("a line that ends in the top left corner is cut off there")
{
	Rect const rect(0, 0, 23, 17);
	Point2D const corner(0, 0);

	Check_Line(rect, Point2D(-29, 15), corner, corner, corner);
	Check_Line(rect, corner, Point2D(-29, 15), corner, corner);

	for (int x = -200; x < 0; x++) {
		for (int y = 1; y < 200; y++) {
			Check_Line(rect, Point2D(x, y), corner, corner, corner);
			Check_Line(rect, Point2D(y, x), corner, corner, corner);
		}
	}
}
