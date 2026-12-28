/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests which targets a torpedo may be fired at and what stops one on its way.
//
// Needs no game data.

#include "torpedo.h"

#include "doctest/doctest.h"

namespace {

constexpr bool TARGET = true;
constexpr bool FRIENDLY = true;
constexpr bool IN_AIR = true;

}


TEST_CASE("a torpedo may be fired only at a target on water")
{
	for (int land = LAND_FIRST; land < LAND_COUNT; land++) {
		CAPTURE(land);
		CHECK(May_Torpedo_Fire_At(LandType(land), false) == (land == LAND_WATER));
	}
}


TEST_CASE("a torpedo may not be fired at a target on a bridge over water")
{
	CHECK_FALSE(May_Torpedo_Fire_At(LAND_WATER, true));
}


TEST_CASE("a torpedo stops in the first cell that is not water")
{
	CHECK(Torpedo_Stop(LAND_WATER, false, false) == TORPEDO_STOP_NONE);
	for (int land = LAND_FIRST; land < LAND_COUNT; land++) {
		if (land == LAND_WATER) continue;
		CAPTURE(land);
		CHECK(Torpedo_Stop(LandType(land), false, false) == TORPEDO_STOP_SHORE);
		CHECK(Torpedo_Stop(LandType(land), false, true) == TORPEDO_STOP_SHORE);
	}
}


TEST_CASE("a torpedo stops at a bridge cell that is not water and passes under one that is")
{
	CHECK(Torpedo_Stop(LAND_CLEAR, true, false) == TORPEDO_STOP_BRIDGE);
	CHECK(Torpedo_Stop(LAND_BEACH, true, true) == TORPEDO_STOP_BRIDGE);
	CHECK(Torpedo_Stop(LAND_WATER, true, false) == TORPEDO_STOP_NONE);
	CHECK(Torpedo_Stop(LAND_WATER, true, true) == TORPEDO_STOP_OBJECT);
}


TEST_CASE("a torpedo stops at an enemy it passes and not at a friend")
{
	CHECK(Torpedo_Stop(LAND_WATER, false, Is_Torpedo_Obstacle(!TARGET, !FRIENDLY, !IN_AIR)) == TORPEDO_STOP_OBJECT);
	CHECK(Torpedo_Stop(LAND_WATER, false, Is_Torpedo_Obstacle(!TARGET, FRIENDLY, !IN_AIR)) == TORPEDO_STOP_NONE);
}


TEST_CASE("a torpedo stops at its target even when the target is friendly")
{
	CHECK(Is_Torpedo_Obstacle(TARGET, FRIENDLY, !IN_AIR));
	CHECK(Is_Torpedo_Obstacle(TARGET, !FRIENDLY, !IN_AIR));
}


TEST_CASE("a torpedo passes below an object in the air")
{
	CHECK_FALSE(Is_Torpedo_Obstacle(!TARGET, !FRIENDLY, IN_AIR));
	CHECK_FALSE(Is_Torpedo_Obstacle(TARGET, !FRIENDLY, IN_AIR));
}
