/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the statistics of a house.
//
// Needs no game data.

#include "housestats.h"
#include "savestream.h"

#include "doctest/doctest.h"

#include <vector>

// Normally in saveload.cpp.
unsigned int ExpectedGameVersion = 0;


TEST_CASE("each category and type has a count of its own")
{
	HouseStatsClass stats;
	stats.Lost[RTTI_UNIT].Increment(7);
	stats.Lost[RTTI_UNIT].Increment(7);
	stats.Lost[RTTI_UNIT].Increment(2);
	stats.Lost[RTTI_AIRCRAFT].Increment(7);
	stats.Received[RTTI_INFANTRY].Increment(7);

	CHECK(stats.Lost[RTTI_UNIT].Value(7) == 2);
	CHECK(stats.Lost[RTTI_UNIT].Value(2) == 1);
	CHECK(stats.Lost[RTTI_UNIT].Value(3) == 0);
	CHECK(stats.Lost[RTTI_UNIT].Total() == 3);
	CHECK(stats.Lost[RTTI_AIRCRAFT].Value(7) == 1);
	CHECK(stats.Lost[RTTI_INFANTRY].Value(7) == 0);
	CHECK(stats.Lost[RTTI_BUILDING].Value(7) == 0);
	CHECK(stats.Received[RTTI_INFANTRY].Value(7) == 1);
	CHECK(stats.Captured[RTTI_INFANTRY].Value(7) == 0);

	CHECK_MESSAGE(stats.Lost[RTTI_UNIT].Value(1000) == 0, "a type that was never counted");
}


TEST_CASE("destroyed objects are counted for each owner")
{
	HouseStatsClass stats;
	stats.Destroyed[0][RTTI_UNIT].Increment(4);
	stats.Destroyed[1][RTTI_UNIT].Increment(4);
	stats.Destroyed[HOUSE_MAX - 1][RTTI_UNIT].Increment(4);
	stats.Destroyed[1][RTTI_BUILDING].Increment(4);

	CHECK(stats.Destroyed[1][RTTI_UNIT].Value(4) == 1);
	CHECK(stats.Destroyed[2][RTTI_UNIT].Value(4) == 0);
	CHECK(stats.Total_Destroyed(RTTI_UNIT, 4) == 3);
	CHECK(stats.Total_Destroyed(RTTI_BUILDING, 4) == 1);
	CHECK(stats.Total_Destroyed(RTTI_UNIT, 5) == 0);
}


TEST_CASE("a save keeps every count")
{
	HouseStatsClass stats;
	stats.Received[RTTI_INFANTRY].Increment(3);
	stats.Lost[RTTI_AIRCRAFT].Increment(1);
	stats.Captured[RTTI_BUILDING].Increment(12);
	stats.Destroyed[2][RTTI_BUILDING].Increment(3);
	stats.Destroyed[HOUSE_MAX - 1][RTTI_UNIT].Increment(40);
	stats.Crates.Increment(6);
	stats.PointTotal = -5;
	stats.CreditsSpent = 700;
	stats.HarvestedCredits = 25;

	std::vector<unsigned char> buffer;
	{
		SaveStreamClass stream(buffer, SaveStreamClass::MODE_SAVE);
		stream.Serialize(stats);
	}

	// The loaded house already has counts.
	HouseStatsClass loaded;
	loaded.Lost[RTTI_UNIT].Increment(90);
	loaded.Crates.Increment(1);
	SaveStreamClass stream(buffer, SaveStreamClass::MODE_LOAD);
	stream.Serialize(loaded);

	CHECK(stream.Offset() == stream.Size());
	CHECK(loaded.Received[RTTI_INFANTRY].Value(3) == 1);
	CHECK(loaded.Lost[RTTI_AIRCRAFT].Value(1) == 1);
	CHECK(loaded.Lost[RTTI_UNIT].Value(90) == 0);
	CHECK(loaded.Captured[RTTI_BUILDING].Value(12) == 1);
	CHECK(loaded.Destroyed[2][RTTI_BUILDING].Value(3) == 1);
	CHECK(loaded.Destroyed[HOUSE_MAX - 1][RTTI_UNIT].Value(40) == 1);
	CHECK(loaded.Crates.Value(6) == 1);
	CHECK(loaded.Crates.Value(1) == 0);
	CHECK(loaded.PointTotal == -5);
	CHECK(loaded.CreditsSpent == 700);
	CHECK(loaded.HarvestedCredits == 25);
}
