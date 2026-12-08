/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "prodcat.hh"
#include "rtti.hh"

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


// The queues one factory building serves: at most one per category.
struct ServedQueueList {
	ProductionQueueType const * begin(void) const {return(Queues);}
	ProductionQueueType const * end(void) const {return(Queues + Count);}

	ProductionQueueType Queues[PRODCAT_COUNT] = {};
	int Count = 0;
};


// One production in progress for a house, with the objects queued behind it. It exists only
// while its factory does. A queue with no structure is the house's shared queue of its type; a
// queue with a structure is that structure's own production.
struct ProductionQueue {
	ProductionQueueType Type;
	BuildingClass * Structure = nullptr;
	FactoryClass * Factory = nullptr;

	// Saves or loads this production queue.
	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Type.Kind);
		stream.Serialize(Type.Category);
		stream.Serialize(Structure);
		stream.Serialize(Factory);
	}
};
