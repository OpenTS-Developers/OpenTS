/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the production queue names that [General] AISharedQueues= accepts.
//
// Needs no game data.

#include "prodqueue.h"

#include "doctest/doctest.h"


TEST_CASE("each queue name selects its kind and production category")
{
	CHECK(Production_Queue_From_Name("Infantry") == ProductionQueueType(RTTI_INFANTRYTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name("Vehicle") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name("Aircraft") == ProductionQueueType(RTTI_AIRCRAFTTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name("Building") == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name("Naval") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_NAVAL));
	CHECK(Production_Queue_From_Name("Defense") == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFENSE));
}


TEST_CASE("the six names select six different queue slots")
{
	char const * const names[] = {"Infantry", "Vehicle", "Aircraft", "Building", "Naval", "Defense"};
	bool seen[ProductionQueueType::COUNT] = {};
	for (char const * name : names) {
		int const index = Production_Queue_From_Name(name).Index();
		REQUIRE(index >= 0);
		REQUIRE(index < ProductionQueueType::COUNT);
		CHECK_MESSAGE(!seen[index], name);
		seen[index] = true;
	}
}


TEST_CASE("names compare without regard to case")
{
	CHECK(Production_Queue_From_Name("vehicle") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name("NAVAL") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_NAVAL));
	CHECK(Production_Queue_From_Name("dEfEnSe") == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFENSE));
}


TEST_CASE("an unknown name selects no queue")
{
	char const * const names[] = {"Tank", "Default", "UnitType", "Vehicles", "Vehicl", "", " Vehicle"};
	for (char const * name : names) {
		ProductionQueueType const queue = Production_Queue_From_Name(name);
		CHECK_MESSAGE(queue.Kind == RTTI_NONE, name);
		CHECK_MESSAGE(queue.Index() == -1, name);
	}
}


static_assert(Production_Queue_From_Name("Building").Index() == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFAULT).Index());
