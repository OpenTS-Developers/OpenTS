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
#include <string_view>

class BuildingClass;
class FactoryClass;


// A production queue type is an object kind plus a production category. A house runs at most
// one shared production queue of each type.
struct ProductionQueueType {
	static constexpr int KIND_COUNT = 4;
	static constexpr int COUNT = KIND_COUNT * PRODCAT_COUNT;

	constexpr ProductionQueueType(void) = default;
	constexpr ProductionQueueType(RTTIType kind, ProdCategoryType category) : Kind(kind), Category(category) {}

	// Returns the slot in a house's per-queue tables, or -1 for a kind no factory builds or a
	// category out of range. Saves store those tables in slot order.
	constexpr int Index(void) const
	{
		if (Category < PRODCAT_FIRST || Category >= PRODCAT_COUNT) {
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

	// Every queue type in slot order, with type RTTIs.
	static constexpr auto All(void)
	{
		return(std::views::iota(0, COUNT) | std::views::transform(At_Index));
	}

	// The queue types of one kind, in category order.
	static constexpr auto Of_Kind(RTTIType kind)
	{
		return(std::views::iota(int(PRODCAT_FIRST), int(PRODCAT_COUNT))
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


// Returns the queue type for an AISharedQueues= name, ignoring case, or a type with kind
// RTTI_NONE for an unknown name.
constexpr ProductionQueueType Production_Queue_From_Name(std::string_view name)
{
	struct NamedQueue {
		std::string_view Name;
		ProductionQueueType Type;
	};

	constexpr NamedQueue names[] = {
		{"Infantry", {RTTI_INFANTRYTYPE, PRODCAT_DEFAULT}},
		{"Vehicle", {RTTI_UNITTYPE, PRODCAT_DEFAULT}},
		{"Aircraft", {RTTI_AIRCRAFTTYPE, PRODCAT_DEFAULT}},
		{"Building", {RTTI_BUILDINGTYPE, PRODCAT_DEFAULT}},
		{"Naval", {RTTI_UNITTYPE, PRODCAT_NAVAL}},
		{"Defense", {RTTI_BUILDINGTYPE, PRODCAT_DEFENSE}},
	};

	for (NamedQueue const & entry : names) {
		if (Production_Names_Match(entry.Name, name)) {
			return(entry.Type);
		}
	}
	return {};
}


// Returns the production category an INI name gives, ignoring case, or PRODCAT_NONE for an
// unknown name.
constexpr ProdCategoryType Production_Category_From_Name(std::string_view name)
{
	constexpr std::string_view names[PRODCAT_COUNT] = {"Default", "Naval", "Defense"};
	for (int category = PRODCAT_FIRST; category < PRODCAT_COUNT; category++) {
		if (Production_Names_Match(names[category], name)) {
			return(ProdCategoryType(category));
		}
	}
	return(PRODCAT_NONE);
}


// Returns the categories a comma-separated FactoryCategories= list names, as a mask with bit
// 1 << ProdCategoryType set for each. Spaces around a name and empty entries are ignored;
// unknown is called with each other name that is not a category.
template<typename Unknown>
constexpr unsigned Production_Categories_From_List(std::string_view list, Unknown && unknown)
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
			ProdCategoryType const category = Production_Category_From_Name(name);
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
