/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the production category list that [ProductionCategories] extends, the production queue
// names that [General] AISharedQueues= accepts and the category lists that FactoryCategories=
// accepts.
//
// Needs no game data.

#include "prodqueue.h"

#include "doctest/doctest.h"

#include <ostream>
#include <string>
#include <string_view>
#include <vector>


static ProductionCategoryList const Builtin;


static ProductionCategoryList With_Hover(void)
{
	ProductionCategoryList categories;
	categories.Add("Hover");
	return(categories);
}


TEST_CASE("the list starts with the built-in categories")
{
	CHECK(Builtin.Count() == PRODCAT_BUILTIN_COUNT);
	CHECK(Builtin.Name(PRODCAT_DEFAULT) == "Default");
	CHECK(Builtin.Name(PRODCAT_NAVAL) == "Naval");
	CHECK(Builtin.Name(PRODCAT_DEFENSE) == "Defense");
	CHECK(Builtin.Name(PRODCAT_BUILTIN_COUNT).empty());
}


TEST_CASE("each category name selects its category, ignoring case")
{
	CHECK(Builtin.Find("Default") == PRODCAT_DEFAULT);
	CHECK(Builtin.Find("naval") == PRODCAT_NAVAL);
	CHECK(Builtin.Find("DEFENSE") == PRODCAT_DEFENSE);
	CHECK(Builtin.Find("Vehicle") == PRODCAT_NONE);
	CHECK(Builtin.Find("") == PRODCAT_NONE);
}


TEST_CASE("an added category follows the built-in ones")
{
	ProductionCategoryList categories;
	CHECK(categories.Add("Hover") == PRODCAT_BUILTIN_COUNT);
	CHECK(categories.Add("Tech") == PRODCAT_BUILTIN_COUNT + 1);
	CHECK(categories.Count() == PRODCAT_BUILTIN_COUNT + 2);
	CHECK(categories.Find("hover") == PRODCAT_BUILTIN_COUNT);
	CHECK(categories.Name(ProdCategoryType(PRODCAT_BUILTIN_COUNT + 1)) == "Tech");
}


TEST_CASE("adding a known name returns its category and adds nothing")
{
	ProductionCategoryList categories;
	CHECK(categories.Add("naval") == PRODCAT_NAVAL);
	CHECK(categories.Add("Hover") == PRODCAT_BUILTIN_COUNT);
	CHECK(categories.Add("HOVER") == PRODCAT_BUILTIN_COUNT);
	CHECK(categories.Count() == PRODCAT_BUILTIN_COUNT + 1);
}


TEST_CASE("a name that is empty or has a separator is not added")
{
	ProductionCategoryList categories;
	std::string const long_name(100, 'x');
	CHECK(categories.Add("") == PRODCAT_NONE);
	CHECK(categories.Add("Hover,Tech") == PRODCAT_NONE);
	CHECK(categories.Add("Vehicle:Hover") == PRODCAT_NONE);
	CHECK(categories.Count() == PRODCAT_BUILTIN_COUNT);
	CHECK(categories.Add(long_name) == PRODCAT_BUILTIN_COUNT);
	CHECK(categories.Name(PRODCAT_BUILTIN_COUNT) == long_name);
}


TEST_CASE("the list holds at most PRODCAT_MAX categories")
{
	ProductionCategoryList categories;
	for (int index = PRODCAT_BUILTIN_COUNT; index < PRODCAT_MAX; index++) {
		CHECK(categories.Add("Extra" + std::to_string(index)) == index);
	}
	CHECK(categories.Count() == PRODCAT_MAX);
	CHECK(categories.Add("Overflow") == PRODCAT_NONE);
	CHECK(categories.Add("Extra5") == 5);
	CHECK(categories.Count() == PRODCAT_MAX);
}


TEST_CASE("each kind name selects its kind in the default category")
{
	CHECK(Production_Queue_From_Name(Builtin, "Infantry") == ProductionQueueType(RTTI_INFANTRYTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name(Builtin, "Vehicle") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name(Builtin, "Aircraft") == ProductionQueueType(RTTI_AIRCRAFTTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name(Builtin, "Building") == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFAULT));
}


TEST_CASE("Naval and Defense alone name the vehicle and building queues of their categories")
{
	CHECK(Production_Queue_From_Name(Builtin, "Naval") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_NAVAL));
	CHECK(Production_Queue_From_Name(Builtin, "Defense") == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFENSE));
	CHECK(Production_Queue_From_Name(Builtin, "Vehicle:Naval") == Production_Queue_From_Name(Builtin, "Naval"));
	CHECK(Production_Queue_From_Name(Builtin, "Building:Defense") == Production_Queue_From_Name(Builtin, "Defense"));
}


TEST_CASE("a kind and category name select that queue")
{
	ProductionCategoryList const categories = With_Hover();
	CHECK(Production_Queue_From_Name(categories, "Vehicle:Hover") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_BUILTIN_COUNT));
	CHECK(Production_Queue_From_Name(categories, "infantry:NAVAL") == ProductionQueueType(RTTI_INFANTRYTYPE, PRODCAT_NAVAL));
	CHECK(Production_Queue_From_Name(categories, "Building:Default") == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFAULT));
}


TEST_CASE("the old names select six different queue slots")
{
	char const * const names[] = {"Infantry", "Vehicle", "Aircraft", "Building", "Naval", "Defense"};
	bool seen[ProductionQueueType::COUNT] = {};
	for (char const * name : names) {
		int const index = Production_Queue_From_Name(Builtin, name).Index();
		REQUIRE(index >= 0);
		REQUIRE(index < ProductionQueueType::COUNT);
		CHECK_MESSAGE(!seen[index], name);
		seen[index] = true;
	}
}


TEST_CASE("names compare without regard to case")
{
	CHECK(Production_Queue_From_Name(Builtin, "vehicle") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_DEFAULT));
	CHECK(Production_Queue_From_Name(Builtin, "NAVAL") == ProductionQueueType(RTTI_UNITTYPE, PRODCAT_NAVAL));
	CHECK(Production_Queue_From_Name(Builtin, "dEfEnSe") == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFENSE));
}


TEST_CASE("an unknown name selects no queue")
{
	ProductionCategoryList const categories = With_Hover();
	char const * const names[] = {
		"Tank", "Default", "Hover", "UnitType", "Vehicles", "Vehicl", "", " Vehicle",
		"Vehicle:", "Vehicle:Tech", "Tank:Hover", ":Hover", "Vehicle: Hover", "Vehicle:Hover:Naval",
	};
	for (char const * name : names) {
		ProductionQueueType const queue = Production_Queue_From_Name(categories, name);
		CHECK_MESSAGE(queue.Kind == RTTI_NONE, name);
		CHECK_MESSAGE(queue.Index() == -1, name);
	}
}


static_assert(Production_Queue_From_Name(ProductionCategoryList(), "Building").Index() == ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFAULT).Index());


TEST_CASE("a FactoryCategories list sets one bit per named category")
{
	ProductionCategoryList const categories = With_Hover();
	int unknown = 0;
	auto count = [&unknown](std::string_view) {unknown++;};

	CHECK(Production_Categories_From_List(categories, "Defense", count) == (1u << PRODCAT_DEFENSE));
	CHECK(Production_Categories_From_List(categories, "Default,Naval", count) == ((1u << PRODCAT_DEFAULT) | (1u << PRODCAT_NAVAL)));
	CHECK(Production_Categories_From_List(categories, " default , DEFENSE ", count) == ((1u << PRODCAT_DEFAULT) | (1u << PRODCAT_DEFENSE)));
	CHECK(Production_Categories_From_List(categories, "Naval,Naval", count) == (1u << PRODCAT_NAVAL));
	CHECK(Production_Categories_From_List(categories, "hover", count) == (1u << PRODCAT_BUILTIN_COUNT));
	CHECK(unknown == 0);
}


TEST_CASE("a FactoryCategories list skips empty entries and reports unknown names")
{
	std::vector<std::string> unknown;
	auto record = [&unknown](std::string_view name) {unknown.emplace_back(name);};

	CHECK(Production_Categories_From_List(Builtin, "", record) == 0);
	CHECK(Production_Categories_From_List(Builtin, " , ,", record) == 0);
	CHECK(unknown.empty());

	CHECK(Production_Categories_From_List(Builtin, "Naval,Hover, Tech ,Defense", record) == ((1u << PRODCAT_NAVAL) | (1u << PRODCAT_DEFENSE)));
	REQUIRE(unknown.size() == 2);
	CHECK(unknown[0] == "Hover");
	CHECK(unknown[1] == "Tech");
}
