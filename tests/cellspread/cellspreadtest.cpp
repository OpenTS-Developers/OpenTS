/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests how far a CellSpread= radius reaches, how much damage is left at each distance, and how the
// distance to a structure of several cells is measured.
//
// Needs no game data.

#include "always.h"

#include "cellspread.h"

#include "doctest/doctest.h"

#include <climits>
#include <initializer_list>

namespace {

int Damage_At(int damage, double cells, int distance, double percent_at_max)
{
	return((int)(damage * Cell_Spread_Falloff(Cell_Spread_Range(cells), distance, percent_at_max)));
}


int Structure_Distance(Coord const & impact, Cell const & origin, Cell const * list)
{
	return(Nearest_Occupied_Distance(impact.As_Cell(), origin, list, [&](Cell const & cell) {
		return(impact.Distance_To(cell.As_Coord()));
	}));
}


Cell const TWO_BY_THREE[] = {
	Cell(0, 0), Cell(1, 0),
	Cell(0, 1), Cell(1, 1),
	Cell(0, 2), Cell(1, 2),
	REFRESH_EOL
};

Cell const ORIGIN(20, 30);

}


TEST_CASE("a radius in cells becomes leptons rounded down")
{
	CHECK(Cell_Spread_Range(0.0) == 0);
	CHECK(Cell_Spread_Range(0.5) == 128);
	CHECK(Cell_Spread_Range(1.1) == 281);
	CHECK(Cell_Spread_Range(3.0) == 768);
	CHECK(Cell_Spread_Range(1024.0) == 262144);
	CHECK(Cell_Spread_Range(1e30) == 262144);
}


TEST_CASE("the edge is inside the radius")
{
	int range = Cell_Spread_Range(2.0);
	CHECK(Is_In_Cell_Spread(0, range));
	CHECK(Is_In_Cell_Spread(range, range));
	CHECK_FALSE(Is_In_Cell_Spread(range + 1, range));
}


TEST_CASE("a zero radius reaches only the impact point and deals full damage there")
{
	CHECK(Is_In_Cell_Spread(0, Cell_Spread_Range(0.0)));
	CHECK_FALSE(Is_In_Cell_Spread(1, Cell_Spread_Range(0.0)));
	CHECK(Cell_Spread_Reach(Cell_Spread_Range(0.0)) == 0);
	CHECK(Damage_At(100, 0.0, 0, 0.0) == 100);
}


TEST_CASE("the searched cells hold every object within the range")
{
	for (int range : {1, 128, 255, 256, 257, 384, 512, 700}) {
		int reach = Cell_Spread_Reach(range);
		for (int offset = 0; offset < CELL_LEPTON_W; offset++) {
			int impact = 10 * CELL_LEPTON_W + offset;
			REQUIRE((impact + range) / CELL_LEPTON_W <= 10 + reach);
			REQUIRE((impact - range) / CELL_LEPTON_W >= 10 - reach);
		}
	}
}


TEST_CASE("damage falls evenly from the impact to PercentAtMax at the edge")
{
	CHECK(Damage_At(200, 2.0, 0, 0.5) == 200);
	CHECK(Damage_At(200, 2.0, 128, 0.5) == 175);
	CHECK(Damage_At(200, 2.0, 256, 0.5) == 150);
	CHECK(Damage_At(200, 2.0, 512, 0.5) == 100);

	CHECK(Damage_At(200, 2.0, 256, 0.0) == 100);
	CHECK(Damage_At(200, 2.0, 512, 0.0) == 0);
	CHECK(Damage_At(200, 2.0, 512, 1.0) == 200);
	CHECK(Damage_At(100, 2.0, 512, 1.5) == 150);
}


TEST_CASE("the falloff is exact at the impact and at the edge")
{
	for (int percent = 0; percent <= 200; percent++) {
		double percent_at_max = percent / 100.0;
		for (double cells : {0.3, 1.0, 1.5, 7.7}) {
			int range = Cell_Spread_Range(cells);
			REQUIRE(Cell_Spread_Falloff(range, 0, percent_at_max) == 1.0);
			REQUIRE(Cell_Spread_Falloff(range, range, percent_at_max) == percent_at_max);
		}
	}
}


TEST_CASE("a distance past the edge or a negative share never turns damage into healing")
{
	CHECK(Damage_At(200, 1.0, 1000, 0.25) == 50);
	CHECK(Damage_At(200, 1.0, 256, -1.0) == 0);
	CHECK(Damage_At(200, 1.0, 64, -1.0) == 100);
}


TEST_CASE("a structure is measured from its nearest cell")
{
	// Two cells left of the bottom row, whose center is closer than the structure's origin or middle.
	CHECK(Structure_Distance(Cell(18, 32).As_Coord(), ORIGIN, TWO_BY_THREE) == 2 * CELL_LEPTON_W);
	CHECK(Structure_Distance(Cell(23, 31).As_Coord(), ORIGIN, TWO_BY_THREE) == 2 * CELL_LEPTON_W);

	// Three cells right and four down from the bottom right cell.
	CHECK(Structure_Distance(Cell(24, 36).As_Coord(), ORIGIN, TWO_BY_THREE) == 5 * CELL_LEPTON_W);
}


TEST_CASE("an impact anywhere in a structure's cells is a direct hit")
{
	for (int index = 0; index < 6; index++) {
		Cell cell(ORIGIN + TWO_BY_THREE[index]);
		Coord corner(cell.X * CELL_LEPTON_W, cell.Y * CELL_LEPTON_H);
		CHECK(Structure_Distance(corner, ORIGIN, TWO_BY_THREE) == 0);
		CHECK(Structure_Distance(corner + Coord(255, 255), ORIGIN, TWO_BY_THREE) == 0);
	}
}


TEST_CASE("a structure with no cells has no nearest cell")
{
	Cell const none[] = {REFRESH_EOL};
	CHECK(Structure_Distance(ORIGIN.As_Coord(), ORIGIN, none) == INT_MAX);
}
