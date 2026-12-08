/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the production queue names that [General] AISharedQueues= accepts and the category
// names that ProductionCategory= and FactoryCategories= accept.
//
// Needs no game data.

#include "prodqueue.h"

#include "doctest/doctest.h"

#include <string>
#include <string_view>
#include <vector>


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


TEST_CASE("each category name selects its category, ignoring case")
{
	CHECK(Production_Category_From_Name("Default") == PRODCAT_DEFAULT);
	CHECK(Production_Category_From_Name("naval") == PRODCAT_NAVAL);
	CHECK(Production_Category_From_Name("DEFENSE") == PRODCAT_DEFENSE);
	CHECK(Production_Category_From_Name("Vehicle") == PRODCAT_NONE);
	CHECK(Production_Category_From_Name("") == PRODCAT_NONE);
}


TEST_CASE("a FactoryCategories list sets one bit per named category")
{
	int unknown = 0;
	auto count = [&unknown](std::string_view) {unknown++;};

	CHECK(Production_Categories_From_List("Defense", count) == (1u << PRODCAT_DEFENSE));
	CHECK(Production_Categories_From_List("Default,Naval", count) == ((1u << PRODCAT_DEFAULT) | (1u << PRODCAT_NAVAL)));
	CHECK(Production_Categories_From_List(" default , DEFENSE ", count) == ((1u << PRODCAT_DEFAULT) | (1u << PRODCAT_DEFENSE)));
	CHECK(Production_Categories_From_List("Naval,Naval", count) == (1u << PRODCAT_NAVAL));
	CHECK(unknown == 0);
}


TEST_CASE("a FactoryCategories list skips empty entries and reports unknown names")
{
	std::vector<std::string> unknown;
	auto record = [&unknown](std::string_view name) {unknown.emplace_back(name);};

	CHECK(Production_Categories_From_List("", record) == 0);
	CHECK(Production_Categories_From_List(" , ,", record) == 0);
	CHECK(unknown.empty());

	CHECK(Production_Categories_From_List("Naval,Hover, Tech ,Defense", record) == ((1u << PRODCAT_NAVAL) | (1u << PRODCAT_DEFENSE)));
	REQUIRE(unknown.size() == 2);
	CHECK(unknown[0] == "Hover");
	CHECK(unknown[1] == "Tech");
}
