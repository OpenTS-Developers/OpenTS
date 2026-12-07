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


// A production queue is an object kind plus a production category. A house runs at most one
// factory per queue.
struct ProductionQueue {
	static constexpr int KIND_COUNT = 4;
	static constexpr int COUNT = KIND_COUNT * PRODCAT_COUNT;

	constexpr ProductionQueue(void) = default;
	constexpr ProductionQueue(RTTIType kind, ProdCategoryType category) : Kind(kind), Category(category) {}

	// Returns the slot in a house's factory table, or -1 for a kind no factory builds.
	// Slots keep the order a save stores a house's factories in.
	constexpr int Index(void) const
	{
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
	static constexpr ProductionQueue At_Index(int index)
	{
		constexpr RTTIType kinds[KIND_COUNT] = {RTTI_AIRCRAFTTYPE, RTTI_INFANTRYTYPE, RTTI_UNITTYPE, RTTI_BUILDINGTYPE};
		return {kinds[index % KIND_COUNT], ProdCategoryType(index / KIND_COUNT)};
	}

	// Kinds compare as given, so an object RTTI and its type RTTI are different queues here.
	constexpr bool operator==(ProductionQueue const &) const = default;

	RTTIType Kind = RTTI_NONE;
	ProdCategoryType Category = PRODCAT_DEFAULT;
};


// The queues one factory building serves: at most one per category.
struct ServedQueueList {
	ProductionQueue const * begin(void) const {return(Queues);}
	ProductionQueue const * end(void) const {return(Queues + Count);}

	ProductionQueue Queues[PRODCAT_COUNT] = {};
	int Count = 0;
};
