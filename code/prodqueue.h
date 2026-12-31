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


struct ProductionQueueType {
	static constexpr int KIND_COUNT = 4;
	static constexpr int COUNT = KIND_COUNT * PRODCAT_MAX;

	constexpr ProductionQueueType(void) = default;
	constexpr ProductionQueueType(RTTIType kind, ProdCategoryType category) : Kind(kind), Category(category) {}

	// Returns -1 if nothing can be produced in this queue.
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

	static constexpr ProductionQueueType At_Index(int index)
	{
		constexpr RTTIType kinds[KIND_COUNT] = {RTTI_AIRCRAFTTYPE, RTTI_INFANTRYTYPE, RTTI_UNITTYPE, RTTI_BUILDINGTYPE};
		return {kinds[index % KIND_COUNT], ProdCategoryType(index / KIND_COUNT)};
	}

	static constexpr auto All(int category_count)
	{
		return(std::views::iota(0, category_count * KIND_COUNT) | std::views::transform(At_Index));
	}

	static constexpr auto Of_Kind(RTTIType kind, int category_count)
	{
		return(std::views::iota(int(PRODCAT_FIRST), category_count)
			| std::views::transform([kind](int category) {return(ProductionQueueType(kind, ProdCategoryType(category)));}));
	}

	constexpr bool operator==(ProductionQueueType const &) const = default;

	RTTIType Kind = RTTI_NONE;
	ProdCategoryType Category = PRODCAT_DEFAULT;
};


static_assert(ProductionQueueType(RTTI_AIRCRAFTTYPE, PRODCAT_DEFAULT).Index() == 0);
static_assert(ProductionQueueType(RTTI_INFANTRYTYPE, PRODCAT_DEFAULT).Index() == 1);
static_assert(ProductionQueueType(RTTI_UNITTYPE, PRODCAT_DEFAULT).Index() == 2);
static_assert(ProductionQueueType(RTTI_BUILDINGTYPE, PRODCAT_DEFAULT).Index() == 3);


// Not case-sensitive.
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


class ProductionCategoryList {
	public:
		constexpr ProductionCategoryList(void) : Names{"Default", "Naval", "Defense"} {}

		constexpr int Count(void) const {return(int(Names.size()));}

		constexpr auto Queues(void) const {return(ProductionQueueType::All(Count()));}

		constexpr auto Queues_Of(RTTIType kind) const {return(ProductionQueueType::Of_Kind(kind, Count()));}

		constexpr std::string_view Name(ProdCategoryType category) const
		{
			if (category < PRODCAT_FIRST || category >= Count()) {
				return {};
			}
			return(Names[category]);
		}

		constexpr ProdCategoryType Find(std::string_view name) const
		{
			for (int category = PRODCAT_FIRST; category < Count(); category++) {
				if (Production_Names_Match(Names[category], name)) {
					return(ProdCategoryType(category));
				}
			}
			return(PRODCAT_NONE);
		}

		// Returns PRODCAT_NONE if the name isn't allowed or there are too many categories.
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

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Names);
		}

	private:
		std::vector<std::string> Names;
};


// The name is Kind or Kind:Category, such as Vehicle:Naval. For an unknown name, Kind is RTTI_NONE.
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


template<typename Unknown>
// Returns one bit per category. Calls unknown(name) for each name that doesn't exist.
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


struct ProductionQueue {
	ProductionQueueType Type;
	// NULL if all factories of the house share this queue.
	BuildingClass * Structure = nullptr;
	FactoryClass * Factory = nullptr;

	// Time until the AI tries again to place a finished object that was blocked.
	CDTimerClass<FrameTimerClass> PlacementDelay;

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
