/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "ftimer.h"
#include "timer.h"

#include "prodcat.hh"
#include "rtti.hh"

#include <ranges>
#include <string>
#include <string_view>
#include <vector>

class BuildingClass;
class FactoryClass;


// A production queue type is an object kind plus a production category. A house runs at most
// one shared production queue of each type.
struct ProductionQueueType {
	static constexpr int KIND_COUNT = 4;
	static constexpr int COUNT = KIND_COUNT * PRODCAT_MAX;

	constexpr ProductionQueueType(void) = default;
	constexpr ProductionQueueType(RTTIType kind, ProdCategoryType category) : Kind(kind), Category(category) {}

	// Returns the slot in a house's per-queue tables, or -1 for a kind no factory builds or a
	// category out of range. Saves store those tables in slot order.
	constexpr int Index(void) const
	{
		if (Category < PRODCAT_FIRST || Category >= PRODCAT_MAX) {
			return(-1);
		}

		int kind = -1;
		switch (Kind) {
			case RTTI_AIRCRAFT:
			case RTTI_AIRCRAFTTYPE:
				kind = 0;
				break;

			case RTTI_INFANTRY:
			case RTTI_INFANTRYTYPE:
				kind = 1;
				break;

			case RTTI_UNIT:
			case RTTI_UNITTYPE:
				kind = 2;
				break;

			case RTTI_BUILDING:
			case RTTI_BUILDINGTYPE:
				kind = 3;
				break;

			default:
				return(-1);
		}
		return(Category * KIND_COUNT + kind);
	}

	// Returns the queue that owns a table slot, with its kind as a type RTTI.
	static constexpr ProductionQueueType At_Index(int index)
	{
		constexpr RTTIType kinds[KIND_COUNT] = {RTTI_AIRCRAFTTYPE, RTTI_INFANTRYTYPE, RTTI_UNITTYPE, RTTI_BUILDINGTYPE};
		return {kinds[index % KIND_COUNT], ProdCategoryType(index / KIND_COUNT)};
	}

	// Every queue type of the first category_count categories in slot order, with type RTTIs.
	static constexpr auto All(int category_count)
	{
		return(std::views::iota(0, category_count * KIND_COUNT) | std::views::transform(At_Index));
	}

	// The queue types of one kind in the first category_count categories, in category order.
	static constexpr auto Of_Kind(RTTIType kind, int category_count)
	{
		return(std::views::iota(int(PRODCAT_FIRST), category_count)
			| std::views::transform([kind](int category) {return(ProductionQueueType(kind, ProdCategoryType(category)));}));
	}

	// Kinds compare as given, so an object RTTI and its type RTTI are different queues here.
	constexpr bool operator==(ProductionQueueType const &) const = default;

	RTTIType Kind = RTTI_NONE;
	ProdCategoryType Category = PRODCAT_DEFAULT;
};


// Saves store a house's per-queue tables in slot order, so the default category keeps the first slots.
static_assert(ProductionQueueType(RTTI_AIRCRAFTTYPE, PRODCAT_DEFAULT).Index() == 0);
static_assert(ProductionQueueType(RTTI_INFANTRYTYPE, PRODCAT_DEFAULT).Index() == 1);
static_assert(ProductionQueueType(RTTI_UNITTYPE, PRODCAT_DEFAULT).Index() == 2);
static_assert(ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFAULT).Index() == 3);


// Reports whether two INI names match, ignoring ASCII case.
constexpr bool Production_Names_Match(std::string_view a, std::string_view b)
{
	if (a.size() != b.size()) {
		return(false);
	}
	auto lower = [](char c) {return((c >= 'A' && c <= 'Z') ? char(c - 'A' + 'a') : c);};
	for (std::size_t index = 0; index < a.size(); index++) {
		if (lower(a[index]) != lower(b[index])) {
			return(false);
		}
	}
	return(true);
}


// The production categories a game uses: the built-in Default, Naval and Defense, then the
// names [ProductionCategories] adds, in the order they are added, up to PRODCAT_MAX in all.
class ProductionCategoryList {
	public:
		constexpr ProductionCategoryList(void) : Names{"Default", "Naval", "Defense"} {}

		constexpr int Count(void) const {return(int(Names.size()));}

		// Every queue type of the list's categories in slot order, with type RTTIs.
		constexpr auto Queues(void) const {return(ProductionQueueType::All(Count()));}

		// The queue types of one kind in the list's categories, in category order.
		constexpr auto Queues_Of(RTTIType kind) const {return(ProductionQueueType::Of_Kind(kind, Count()));}

		// Returns the category's name, or an empty name for a category not in the list.
		constexpr std::string_view Name(ProdCategoryType category) const
		{
			if (category < PRODCAT_FIRST || category >= Count()) {
				return {};
			}
			return(Names[category]);
		}

		// Returns the category with the name, ignoring case, or PRODCAT_NONE.
		constexpr ProdCategoryType Find(std::string_view name) const
		{
			for (int category = PRODCAT_FIRST; category < Count(); category++) {
				if (Production_Names_Match(Names[category], name)) {
					return(ProdCategoryType(category));
				}
			}
			return(PRODCAT_NONE);
		}

		// Returns the category with the name, adding it at the end when the list has none. Adds
		// nothing and returns PRODCAT_NONE for an empty name, one with a comma or colon, or a
		// new name once the list holds PRODCAT_MAX.
		constexpr ProdCategoryType Add(std::string_view name)
		{
			if (name.empty() || name.find_first_of(",:") != std::string_view::npos) {
				return(PRODCAT_NONE);
			}
			ProdCategoryType const existing = Find(name);
			if (existing != PRODCAT_NONE || Count() >= PRODCAT_MAX) {
				return(existing);
			}
			Names.emplace_back(name);
			return(ProdCategoryType(Count() - 1));
		}

		// Saves or loads the list.
		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Names);
		}

	private:
		std::vector<std::string> Names;
};


// Returns the queue type an AISharedQueues= name gives, ignoring case, or a type with kind
// RTTI_NONE for an unknown name. A name is a kind, optionally followed by a colon and a
// category of the list; Naval and Defense alone stand for Vehicle:Naval and Building:Defense.
constexpr ProductionQueueType Production_Queue_From_Name(ProductionCategoryList const & categories, std::string_view name)
{
	constexpr struct {
		std::string_view Name;
		RTTIType Kind;
	} kinds[] = {
		{"Infantry", RTTI_INFANTRYTYPE},
		{"Vehicle", RTTI_UNITTYPE},
		{"Aircraft", RTTI_AIRCRAFTTYPE},
		{"Building", RTTI_BUILDINGTYPE},
	};

	if (Production_Names_Match(name, "Naval")) {
		return {RTTI_UNITTYPE, PRODCAT_NAVAL};
	}
	if (Production_Names_Match(name, "Defense")) {
		return {RTTI_BUILDINGTYPE, PRODCAT_DEFENSE};
	}

	std::size_t const colon = name.find(':');
	ProdCategoryType category = PRODCAT_DEFAULT;
	if (colon != std::string_view::npos) {
		category = categories.Find(name.substr(colon + 1));
		if (category == PRODCAT_NONE) {
			return {};
		}
	}

	for (auto const & entry : kinds) {
		if (Production_Names_Match(entry.Name, name.substr(0, colon))) {
			return {entry.Kind, category};
		}
	}
	return {};
}


// Returns the categories of the list that a comma-separated FactoryCategories= value names, as
// a mask with bit 1 << ProdCategoryType set for each. Spaces around a name and empty entries
// are ignored; unknown is called with each other name that is not a category.
template<typename Unknown>
constexpr unsigned Production_Categories_From_List(ProductionCategoryList const & categories, std::string_view list, Unknown && unknown)
{
	auto is_space = [](char c) {return(c == ' ' || c == '\t');};
	unsigned mask = 0;
	for (;;) {
		std::size_t const comma = list.find(',');
		std::string_view name = list.substr(0, comma);
		while (!name.empty() && is_space(name.front())) {
			name.remove_prefix(1);
		}
		while (!name.empty() && is_space(name.back())) {
			name.remove_suffix(1);
		}
		if (!name.empty()) {
			ProdCategoryType const category = categories.Find(name);
			if (category != PRODCAT_NONE) {
				mask |= 1u << category;
			} else {
				unknown(name);
			}
		}
		if (comma == std::string_view::npos) {
			break;
		}
		list.remove_prefix(comma + 1);
	}
	return(mask);
}


// One production in progress for a house, with the objects queued behind it. It exists only
// while its factory does. A queue with no structure is the house's shared queue of its type; a
// queue with a structure is that structure's own production.
struct ProductionQueue {
	ProductionQueueType Type;
	BuildingClass * Structure = nullptr;
	FactoryClass * Factory = nullptr;

	// Counts down while the finished object waits to leave.
	CDTimerClass<FrameTimerClass> PlacementDelay;

	// Saves or loads this production queue.
	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Type.Kind);
		stream.Serialize(Type.Category);
		stream.Serialize(Structure);
		stream.Serialize(Factory);
		stream.Serialize(PlacementDelay);
	}
};
