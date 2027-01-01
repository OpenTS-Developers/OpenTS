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

struct PolygonShapeStruct
{
	int Count;

	Point2D * Vertices;

	PolygonShapeStruct(void) :
		Count(0),
		Vertices(NULL) {}

	// Corners of a wave.
	enum {
		END_LEFT,
		END_MIDDLE,
		END_RIGHT,
		START_RIGHT,
		START_MIDDLE,
		START_LEFT
	};

};


struct PolygonRasterStruct
{
	// Number of rows.
	int Count;

	int BaseY;

	// One entry per row from BaseY down. X is the left end and Y the right end, both included.
	Point2D * Points;

	PolygonRasterStruct(void) :
		Count(0),
		BaseY(0),
		Points(NULL) {}

};


void Rasterize_Polygon(const PolygonShapeStruct & shape, PolygonRasterStruct & raster);
void Rasterize_Line_Span(int x0, int y0, int x1, int y1, int axis, int skip, Point2D *&points);
