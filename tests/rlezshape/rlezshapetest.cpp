/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Checks which depth-shape bytes RLE_Blit hands the blitter for each row when the depth
// shape covers only part of the drawn shape: covered pixels read the depth shape, the rest
// read zero.
//
// Needs no game data.

#include <vector>

#include "abuffer.h"
#include "blit.h"
#include "blitter.h"
#include "bsurface.h"
#include "point.h"
#include "rect.h"
#include "zbuffer.h"

#include "doctest/doctest.h"

ABuffer * AlphaBuffer;

namespace {

int const SHAPE_W = 6;
int const SHAPE_H = 5;

int const ZSHAPE_W = 4;
int const ZSHAPE_H = 3;

// Records the depth-shape bytes each row offers, one per opaque source pixel.
class RecordingBlitter : public RLEBlitter
{
	public:
		mutable std::vector<std::vector<signed char>> Rows;

		virtual void Blit(void *, void const *, int length, int, int, unsigned short *, unsigned short *, int, int, void * zshape) const override
		{
			signed char const * zs = (signed char const *)zshape;
			Rows.emplace_back(zs, zs + length);
		}
};


// Every row of the source is SHAPE_W opaque pixels behind its two-byte length prefix.
std::vector<unsigned char> Opaque_RLE_Shape()
{
	std::vector<unsigned char> data;
	for (int y = 0; y < SHAPE_H; y++) {
		unsigned short linelength = (unsigned short)(2 + SHAPE_W);
		data.push_back((unsigned char)(linelength & 0xFF));
		data.push_back((unsigned char)(linelength >> 8));
		data.insert(data.end(), SHAPE_W, 1);
	}
	return(data);
}


// Depth-shape byte at (x, y) is 10 * (y + 1) + x + 1, so no covered byte is zero.
std::vector<char> Numbered_Z_Shape()
{
	std::vector<char> data(ZSHAPE_W * ZSHAPE_H);
	for (int y = 0; y < ZSHAPE_H; y++) {
		for (int x = 0; x < ZSHAPE_W; x++) {
			data[y * ZSHAPE_W + x] = (char)(10 * (y + 1) + x + 1);
		}
	}
	return(data);
}


std::vector<std::vector<signed char>> Blit_Against_Z_Shape(Rect const & dcliprect, Rect const & ddrect, Point2D zpoint)
{
	ZBuffer depth(Rect(0, 0, 16, 16));
	ABuffer alpha(Rect(0, 0, 16, 16));
	DepthBuffer = &depth;
	AlphaBuffer = &alpha;

	std::vector<unsigned short> pixels(16 * 16);
	BSurface dest(16, 16, 2, pixels.data());

	std::vector<unsigned char> shapedata = Opaque_RLE_Shape();
	BSurface shape(SHAPE_W, SHAPE_H, 1, shapedata.data());

	std::vector<char> zdata = Numbered_Z_Shape();
	BSurface zshape(ZSHAPE_W, ZSHAPE_H, 1, zdata.data());

	RecordingBlitter blitter;
	Rect const shaperect(0, 0, SHAPE_W, SHAPE_H);
	RLE_Blit(dest, dcliprect, ddrect, shape, shaperect, shaperect, blitter, 0, ZGRAD_90DEG, 1000, 0, &zshape, zpoint);

	DepthBuffer = nullptr;
	AlphaBuffer = nullptr;
	return(blitter.Rows);
}

} // namespace


TEST_CASE("a depth shape that covers part of the drawn shape reads zero outside itself")
{
	// The depth shape's corner lands under source pixel (2, 1).
	std::vector<std::vector<signed char>> rows = Blit_Against_Z_Shape(Rect(0, 0, 16, 16), Rect(2, 2, SHAPE_W, SHAPE_H), Point2D(-2, -1));
	REQUIRE(rows.size() == (size_t)SHAPE_H);

	std::vector<signed char> const zero(SHAPE_W, 0);
	CHECK(rows[0] == zero);
	CHECK(rows[1] == std::vector<signed char>{0, 0, 11, 12, 13, 14});
	CHECK(rows[2] == std::vector<signed char>{0, 0, 21, 22, 23, 24});
	CHECK(rows[3] == std::vector<signed char>{0, 0, 31, 32, 33, 34});
	CHECK(rows[4] == zero);
}


TEST_CASE("a clipped blit inside the depth shape reads the depth shape's own bytes")
{
	// The clip keeps the first two source columns of the first three rows.
	std::vector<std::vector<signed char>> rows = Blit_Against_Z_Shape(Rect(2, 2, 2, 3), Rect(0, 0, SHAPE_W, SHAPE_H), Point2D(1, 0));
	REQUIRE(rows.size() == 3);

	CHECK(rows[0] == std::vector<signed char>{12, 13});
	CHECK(rows[1] == std::vector<signed char>{22, 23});
	CHECK(rows[2] == std::vector<signed char>{32, 33});
}
