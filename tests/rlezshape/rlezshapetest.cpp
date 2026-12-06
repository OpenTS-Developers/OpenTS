/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Checks the depth offsets RLE_Blit hands the blitter for each row, the offsets a depth SHP
// frame supplies, and the building depth shape that replaces BUILDNGZ.SHP.
//
// Needs no game data.

#include <climits>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "abuffer.h"
#include "blit.h"
#include "blitter.h"
#include "bsurface.h"
#include "depthshape.h"
#include "point.h"
#include "rect.h"
#include "rlerle.h"
#include "shapeset.h"
#include "zbuffer.h"

#include "doctest/doctest.h"

ABuffer * AlphaBuffer;

namespace {

int const SHAPE_W = 6;
int const SHAPE_H = 5;

int const ZSHAPE_W = 4;
int const ZSHAPE_H = 3;

// Records the depth offsets each row offers, one per source pixel.
class RecordingBlitter : public RLEBlitter
{
	public:
		mutable std::vector<std::vector<short>> Rows;

		virtual void Blit(void *, void const *, int length, int, int, unsigned short *, unsigned short *, int, int, void * zshape) const override
		{
			short const * zs = (short const *)zshape;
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


void Put_Short(std::vector<unsigned char> & data, size_t offset, int value)
{
	data[offset] = (unsigned char)(value & 0xFF);
	data[offset + 1] = (unsigned char)((value >> 8) & 0xFF);
}


// A one-frame SHP file whose uncompressed frame sits at (`framex`, `framey`) in its canvas.
std::vector<unsigned char> Depth_SHP(int framex, int framey, int width, int height, std::vector<signed char> const & pixels)
{
	size_t const header = 8;
	size_t const record = 24;
	std::vector<unsigned char> data(header + record + pixels.size());
	Put_Short(data, 2, framex + width);
	Put_Short(data, 4, framey + height);
	Put_Short(data, 6, 1);
	Put_Short(data, header + 0, framex);
	Put_Short(data, header + 2, framey);
	Put_Short(data, header + 4, width);
	Put_Short(data, header + 6, height);
	int const offset = (int)(header + record);
	std::memcpy(data.data() + header + 20, &offset, sizeof(offset));
	std::memcpy(data.data() + offset, pixels.data(), pixels.size());
	return(data);
}


// Offset at (x, y) is 10 * (y + 1) + x + 1, so no offset inside the frame is zero.
std::vector<signed char> Numbered_Pixels()
{
	std::vector<signed char> data(ZSHAPE_W * ZSHAPE_H);
	for (int y = 0; y < ZSHAPE_H; y++) {
		for (int x = 0; x < ZSHAPE_W; x++) {
			data[y * ZSHAPE_W + x] = (signed char)(10 * (y + 1) + x + 1);
		}
	}
	return(data);
}


std::vector<std::vector<short>> Blit_Against(DepthShapeClass & zshape, Rect const & dcliprect, Rect const & ddrect, Point2D zpoint)
{
	ZBuffer depth(Rect(0, 0, 16, 16));
	ABuffer alpha(Rect(0, 0, 16, 16));
	DepthBuffer = &depth;
	AlphaBuffer = &alpha;

	std::vector<unsigned short> pixels(16 * 16);
	BSurface dest(16, 16, 2, pixels.data());

	std::vector<unsigned char> shapedata = Opaque_RLE_Shape();
	BSurface shape(SHAPE_W, SHAPE_H, 1, shapedata.data());

	RecordingBlitter blitter;
	Rect const shaperect(0, 0, SHAPE_W, SHAPE_H);
	RLE_Blit(dest, dcliprect, ddrect, shape, shaperect, shaperect, blitter, 0, ZGRAD_90DEG, 1000, 0, &zshape, zpoint);

	DepthBuffer = nullptr;
	AlphaBuffer = nullptr;
	return(blitter.Rows);
}


short Building_Depth(int x, int y)
{
	short scratch = -1000;
	return(*BuildingDepthShape.Row(x, y, 1, &scratch));
}


// The formula behind BUILDNGZ.SHP, one pixel at a time, after the subtraction of 39, with
// the file's column 144 and row 196 at (0, 0).
short Reference_Building_Depth(int x, int y)
{
	int const above = -y;
	int const side = (std::abs(2 * x + 1) - 1) / 4;
	if (above < 0 || side > above) {
		return(0);
	}
	return((short)((above - side) / 3 - side / 3));
}

} // namespace


TEST_CASE("a depth shape that covers part of the drawn shape reads zero outside itself")
{
	std::vector<unsigned char> file = Depth_SHP(0, 0, ZSHAPE_W, ZSHAPE_H, Numbered_Pixels());
	ShapeDepthShapeClass zshape((ShapeSet const *)file.data(), 0);

	// The depth shape's corner lands under source pixel (2, 1).
	std::vector<std::vector<short>> rows = Blit_Against(zshape, Rect(0, 0, 16, 16), Rect(2, 2, SHAPE_W, SHAPE_H), Point2D(-2, -1));
	REQUIRE(rows.size() == (size_t)SHAPE_H);

	std::vector<short> const zero(SHAPE_W, 0);
	CHECK(rows[0] == zero);
	CHECK(rows[1] == std::vector<short>{0, 0, 11, 12, 13, 14});
	CHECK(rows[2] == std::vector<short>{0, 0, 21, 22, 23, 24});
	CHECK(rows[3] == std::vector<short>{0, 0, 31, 32, 33, 34});
	CHECK(rows[4] == zero);
}


TEST_CASE("a clipped blit inside the depth shape reads the depth shape's own offsets")
{
	std::vector<unsigned char> file = Depth_SHP(0, 0, ZSHAPE_W, ZSHAPE_H, Numbered_Pixels());
	ShapeDepthShapeClass zshape((ShapeSet const *)file.data(), 0);

	// The clip keeps the first two source columns of the first three rows.
	std::vector<std::vector<short>> rows = Blit_Against(zshape, Rect(2, 2, 2, 3), Rect(0, 0, SHAPE_W, SHAPE_H), Point2D(1, 0));
	REQUIRE(rows.size() == 3);

	CHECK(rows[0] == std::vector<short>{12, 13});
	CHECK(rows[1] == std::vector<short>{22, 23});
	CHECK(rows[2] == std::vector<short>{32, 33});
}


TEST_CASE("a depth SHP frame reads signed offsets and adds its frame offset to the lookup")
{
	std::vector<signed char> pixels = Numbered_Pixels();
	pixels[0] = -16;
	std::vector<unsigned char> file = Depth_SHP(1, 2, ZSHAPE_W, ZSHAPE_H, pixels);
	ShapeDepthShapeClass zshape((ShapeSet const *)file.data(), 0);

	std::vector<short> scratch(4, -1000);
	short const * row = zshape.Row(-2, -2, 4, scratch.data());
	CHECK(std::vector<short>(row, row + 4) == std::vector<short>{0, -16, 12, 13});

	row = zshape.Row(-1, 1, 4, scratch.data());
	CHECK(std::vector<short>(row, row + 4) == std::vector<short>{0, 0, 0, 0});
}


TEST_CASE("a missing depth SHP reads zero")
{
	ShapeDepthShapeClass zshape(nullptr, 0);

	std::vector<short> scratch(3, -1000);
	short const * row = zshape.Row(0, 0, 3, scratch.data());
	CHECK(std::vector<short>(row, row + 3) == std::vector<short>{0, 0, 0});
}


TEST_CASE("the building depth shape is zero at the south corner and below the front edges")
{
	CHECK(Building_Depth(-1, 0) == 0);
	CHECK(Building_Depth(0, 0) == 0);
	CHECK(Building_Depth(0, 1) == 0);
	CHECK(Building_Depth(0, 204) == 0);
	CHECK(Building_Depth(-44, 0) == 0);
	CHECK(Building_Depth(156, -46) == 0);
}


TEST_CASE("the building depth shape follows BUILDNGZ.SHP inside the file's area")
{
	CHECK(Building_Depth(0, -3) == 1);
	CHECK(Building_Depth(-44, -46) == 1);
	CHECK(Building_Depth(-144, -72) == -23);
	CHECK(Building_Depth(143, -72) == -23);
	CHECK(Building_Depth(0, -196) == 65);
	CHECK(Building_Depth(72, -176) == 34);
	CHECK(Building_Depth(-73, -176) == 34);
}


TEST_CASE("the building depth shape is one higher than BUILDNGZ.SHP where the file was lowered by hand")
{
	// The file reads 34 at both pixels.
	CHECK(Building_Depth(72, -177) == 35);
	CHECK(Building_Depth(-73, -177) == 35);
}


TEST_CASE("the building depth shape keeps its ramp outside the file's area")
{
	CHECK(Building_Depth(0, -199) == 66);
	CHECK(Building_Depth(0, -1080) == 360);
	CHECK(Building_Depth(-154, -96) == -19);
	CHECK(Building_Depth(72, -198) == 42);

	// Too far out to cache, so computed directly.
	CHECK(Building_Depth(10000, -20000) == 3334);
}


TEST_CASE("the building depth shape is the same on both sides of its centre line")
{
	for (int y = -236; y < 4; y += 7) {
		for (int x = -204; x < 0; x += 5) {
			CHECK(Building_Depth(x, y) == Building_Depth(-1 - x, y));
		}
	}
}


TEST_CASE("building depth rows match the formula wherever they start")
{
	std::vector<short> scratch(700, -1000);
	for (int y = -496; y < 24; y += 13) {
		for (int x = -404; x < 156; x += 37) {
			int const count = 1 + (x + 444) % 401;
			short const * row = BuildingDepthShape.Row(x, y, count, scratch.data());
			for (int i = 0; i < count; i++) {
				REQUIRE(row[i] == Reference_Building_Depth(x + i, y));
			}
		}
	}
}


TEST_CASE("a clipped blit reads building depth rows from its first visible pixel")
{
	BuildingDepthShapeClass zshape;

	// The clip removes the first source column and the first source row.
	Point2D const zpoint(-3, -40);
	std::vector<std::vector<short>> rows = Blit_Against(zshape, Rect(0, 0, 16, 16), Rect(-1, -1, SHAPE_W, SHAPE_H), zpoint);
	REQUIRE(rows.size() == (size_t)(SHAPE_H - 1));

	for (int y = 0; y < SHAPE_H - 1; y++) {
		REQUIRE(rows[y].size() == (size_t)(SHAPE_W - 1));
		for (int x = 0; x < SHAPE_W - 1; x++) {
			CHECK(rows[y][x] == Reference_Building_Depth(zpoint.X + 1 + x, zpoint.Y + 1 + y));
		}
	}
}


TEST_CASE("building depth rows too large to cache match the formula")
{
	BuildingDepthShapeClass zshape;
	std::vector<short> scratch(600, -1000);

	for (int y : {-60000, -90000}) {
		short const * row = zshape.Row(-300, y, 600, scratch.data());
		REQUIRE(row == scratch.data());
		for (int i = 0; i < 600; i++) {
			REQUIRE(row[i] == Reference_Building_Depth(-300 + i, y));
		}
	}
}


TEST_CASE("the building depth shape stays within a short at extreme coordinates")
{
	BuildingDepthShapeClass zshape;
	std::vector<short> scratch(100, -1000);
	zshape.Row(0, -10, 100, scratch.data());

	short const * row = zshape.Row(INT_MAX - 10, -5, 100, scratch.data());
	CHECK(std::vector<short>(row, row + 100) == std::vector<short>(100, 0));

	row = zshape.Row(INT_MIN, INT_MIN, 4, scratch.data());
	CHECK(std::vector<short>(row, row + 4) == std::vector<short>(4, 0));

	// Rows above 98,301 pixels read as that row.
	row = zshape.Row(-2, INT_MIN, 4, scratch.data());
	CHECK(std::vector<short>(row, row + 4) == std::vector<short>(4, SHRT_MAX));
	CHECK(Reference_Building_Depth(-2, -98301) == SHRT_MAX);

	scratch[0] = -1000;
	row = zshape.Row(0, -10, 0, scratch.data());
	CHECK(row == scratch.data());
	CHECK(scratch[0] == -1000);
}


TEST_CASE("a blit whose left clip ends inside a transparent run reads each pixel's own depth offset")
{
	ZBuffer depth(Rect(0, 0, 16, 16));
	ABuffer alpha(Rect(0, 0, 16, 16));
	DepthBuffer = &depth;
	AlphaBuffer = &alpha;

	std::vector<unsigned short> pixels(16 * 16);
	BSurface dest(16, 16, 2, pixels.data());

	// Four transparent pixels, then two opaque ones, behind the two-byte length prefix.
	std::vector<unsigned char> shapedata = {6, 0, 0, 4, 1, 1};
	BSurface shape(6, 1, 1, shapedata.data());
	Rect const shaperect(0, 0, 6, 1);

	std::vector<unsigned char> file = Depth_SHP(0, 0, 8, 1, {0, 0, 10, 20, 40, 80, 0, 0});
	ShapeDepthShapeClass zshape((ShapeSet const *)file.data(), 0);

	std::vector<unsigned short> translate(256, 7);
	RLEBlitTransXlatZReadWrite<unsigned short> blitter(translate.data());

	// The clip removes the first two source columns, so source column c lands at x = c - 2.
	RLE_Blit(dest, Rect(0, 0, 16, 16), Rect(-2, 0, 6, 1), shape, shaperect, shaperect, blitter, 0, ZGRAD_90DEG, 1000, 0, &zshape, Point2D(0, 0));

	unsigned short const * row = depth.Get_Buffer_Offset(Point2D(0, 0));
	CHECK(row[0] == 0xFFFF);
	CHECK(row[1] == 0xFFFF);
	CHECK(row[2] - row[3] == 40);
	CHECK(pixels[2] == 7);
	CHECK(pixels[3] == 7);

	DepthBuffer = nullptr;
	AlphaBuffer = nullptr;
}
