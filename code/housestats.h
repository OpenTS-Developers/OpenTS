/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "counter.h"
#include "houseset.h"

#include "rtti.hh"

#include <array>
#include <cstddef>


// A counter for each type of buildings, infantry, vehicles and aircraft.
class TypeCountersClass
{
	public:
		CounterClass & operator[](RTTIType rtti) {return(Counters[Slot(rtti)]);}
		CounterClass const & operator[](RTTIType rtti) const {return(Counters[Slot(rtti)]);}

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Counters);
		}

	private:
		static std::size_t Slot(RTTIType rtti);

		std::array<CounterClass, 4> Counters;
};


// The statistics of a house. Nothing in the game may depend on them, because they aren't part of the
// checksum.
class HouseStatsClass
{
	public:
		int Total_Destroyed(RTTIType rtti, int type) const;

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Received);
			stream.Serialize(Lost);
			stream.Serialize(Captured);
			stream.Serialize(Destroyed);
			stream.Serialize(Crates);
			stream.Serialize(PointTotal);
			stream.Serialize(CreditsSpent);
			stream.Serialize(HarvestedCredits);
		}

		// Everything that the house has ever owned, but no insignificant types.
		TypeCountersClass Received;
		// Destroyed by anyone. Sold and captured objects don't count.
		TypeCountersClass Lost;
		TypeCountersClass Captured;
		// By the number of the house that owned the objects, which can be this house.
		std::array<TypeCountersClass, HOUSE_MAX> Destroyed;

		CounterClass Crates;

		int PointTotal = 0;
		unsigned CreditsSpent = 0;
		// Includes Tiberium that didn't fit into the silos.
		unsigned HarvestedCredits = 0;
};
