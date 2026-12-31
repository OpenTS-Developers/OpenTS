/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "launch/launchstatistics.h"

#include "airctype.h"
#include "builtype.h"
#include "counter.h"
#include "foot.h"
#include "globals.h"
#include "house.h"
#include "housestats.h"
#include "houstype.h"
#include "infatype.h"
#include "mpscore.h"
#include "scenario.h"
#include "session.h"
#include "techno.h"
#include "techtype.h"
#include "unit.h"
#include "unittype.h"
#include "utf8.h"

#include "crate.hh"
#include "rtti.hh"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

// Collects the statistics of the running game.


namespace {

using Launch::CountKind;
using Launch::ObjectCategory;

// ElapsedTimer counts in steps of 16 milliseconds.
constexpr std::uint64_t MICROS_PER_ELAPSED_TICK = 16000;

constexpr std::array CATEGORIES = { ObjectCategory::BUILDING, ObjectCategory::INFANTRY, ObjectCategory::VEHICLE, ObjectCategory::AIRCRAFT };
constexpr std::array KINDS = { CountKind::BUILT, CountKind::KILLED, CountKind::LOST, CountKind::CAPTURED, CountKind::REMAINING };


RTTIType RTTI_Of(ObjectCategory category)
{
	switch (category) {
		case ObjectCategory::BUILDING:
			return(RTTI_BUILDING);

		case ObjectCategory::INFANTRY:
			return(RTTI_INFANTRY);

		case ObjectCategory::VEHICLE:
			return(RTTI_UNIT);

		case ObjectCategory::AIRCRAFT:
			return(RTTI_AIRCRAFT);

		default:
			return(RTTI_NONE);
	}
}


int Type_Total(ObjectCategory category)
{
	switch (category) {
		case ObjectCategory::BUILDING:
			return(BuildingTypes.Count());

		case ObjectCategory::INFANTRY:
			return(InfantryTypes.Count());

		case ObjectCategory::VEHICLE:
			return(UnitTypes.Count());

		case ObjectCategory::AIRCRAFT:
			return(AircraftTypes.Count());

		default:
			return(0);
	}
}


TechnoTypeClass const & Type_Of(ObjectCategory category, int index)
{
	switch (category) {
		case ObjectCategory::BUILDING:
			return(*BuildingTypes[index]);

		case ObjectCategory::INFANTRY:
			return(*InfantryTypes[index]);

		case ObjectCategory::VEHICLE:
			return(*UnitTypes[index]);

		default:
			return(*AircraftTypes[index]);
	}
}


CounterClass const & Built_Of(HouseClass const * house, ObjectCategory category)
{
	switch (category) {
		case ObjectCategory::BUILDING:
			return(house->PBQuantity);

		case ObjectCategory::INFANTRY:
			return(house->PIQuantity);

		case ObjectCategory::VEHICLE:
			return(house->PUQuantity);

		default:
			return(house->PAQuantity);
	}
}


std::string Text(std::string_view text)
{
	return(UTF8::Clean(text, Launch::LimitsType().String));
}


void Count_Owned(TechnoClass const * techno, std::vector<TypeCountersClass> & owned)
{
	owned[techno->House->HeapID][techno->Fetch_RTTI()].Increment(techno->TClass->Fetch_Heap_ID());

	// Passengers aren't on the map.
	for (ObjectClass const * passenger = techno->Cargo.Attached_Object(); passenger != NULL; passenger = passenger->Next) {
		Count_Owned(static_cast<FootClass const *>(passenger), owned);
	}
}


// A destroyed vehicle can stay on the map until its death animation ends or it has sunk.
bool Is_Dying(TechnoClass const * techno)
{
	UnitClass const * unit = dynamic_cast<UnitClass const *>(techno);
	return(techno->Strength <= 0 || techno->IsSinkingFromDeath || (unit != NULL && unit->DeathCounter >= 0));
}


// For each house, without the objects that are still in production.
std::vector<TypeCountersClass> Count_All_Owned(void)
{
	std::vector<TypeCountersClass> owned(Houses.Count());
	for (int index = 0; index < Technos.Count(); index++) {
		TechnoClass const * techno = Technos[index];
		if (techno->IsActive && !techno->IsInLimbo && !Is_Dying(techno)) {
			Count_Owned(techno, owned);
		}
	}
	return(owned);
}


int Type_Count(HouseClass const * house, TypeCountersClass const & owned, CountKind kind, ObjectCategory category, int index)
{
	RTTIType const rtti = RTTI_Of(category);

	switch (kind) {
		case CountKind::BUILT:
			return(Built_Of(house, category).Value(index));

		case CountKind::KILLED:
			// Its own objects aren't kills.
			return(house->Stats.Total_Destroyed(rtti, index) - house->Stats.Destroyed[House_Slot(house)][rtti].Value(index));

		case CountKind::LOST:
			return(house->Stats.Lost[rtti].Value(index));

		case CountKind::CAPTURED:
			return(category == ObjectCategory::BUILDING ? house->Stats.Captured[rtti].Value(index) : 0);

		case CountKind::REMAINING:
			return(owned[rtti].Value(index));

		default:
			return(0);
	}
}


Launch::Message::ObjectType Describe_Type(ObjectCategory category, int index)
{
	TechnoTypeClass const & type = Type_Of(category, index);

	Launch::Message::ObjectType entry;
	entry.Category = category;
	entry.Index = std::uint32_t(index);
	entry.Id = Text(type.Name());
	entry.Name = Text(type.Full_Name());
	entry.Cost = type.Cost;
	if (category == ObjectCategory::VEHICLE) {
		entry.Naval = static_cast<UnitTypeClass const &>(type).IsNaval;
	} else if (category == ObjectCategory::BUILDING) {
		entry.Naval = static_cast<BuildingTypeClass const &>(type).IsNaval;
	}
	entry.Insignificant = type.IsInsignificant;
	return(entry);
}


// For each other house. Insignificant types aren't included.
std::vector<Launch::Message::HouseKills> Get_Kills(HouseClass const * house)
{
	std::vector<Launch::Message::HouseKills> kills;
	for (int victim = 0; victim < Houses.Count(); victim++) {
		if (Houses[victim] == house) {
			continue;
		}
		std::uint32_t units = 0;
		std::uint32_t buildings = 0;
		for (ObjectCategory category : CATEGORIES) {
			CounterClass const & destroyed = house->Stats.Destroyed[victim][RTTI_Of(category)];
			for (int index = 0; index < Type_Total(category); index++) {
				if (!Type_Of(category, index).IsInsignificant) {
					(category == ObjectCategory::BUILDING ? buildings : units) += destroyed.Value(index);
				}
			}
		}
		if (units > 0 || buildings > 0) {
			kills.push_back(Launch::Message::HouseKills{ std::uint32_t(victim), units, buildings, {} });
		}
	}
	return(kills);
}


Launch::Message::HouseSample Get_Sample(HouseClass const * house, TypeCountersClass const & owned, std::vector<Launch::Message::HouseKills> const & kills)
{
	Launch::Message::HouseSample sample;
	sample.House = std::uint32_t(house->HeapID);
	sample.Credits = house->Credits;
	sample.StoredValue = house->Tiberium.Get_Total_Value();
	sample.Spent = house->Stats.CreditsSpent;
	sample.PowerOutput = house->Power;
	sample.PowerDrain = house->Drain;
	sample.Score = house->Stats.PointTotal;
	sample.Defeated = house->IsDefeated;

	std::array<std::uint32_t, CATEGORIES.size() + 1> count = {};
	std::array<std::int64_t, CATEGORIES.size() + 1> value = {};
	std::array<std::uint32_t, CATEGORIES.size() + 1> built = {};
	std::array<std::uint32_t, CATEGORIES.size() + 1> lost = {};
	for (ObjectCategory category : CATEGORIES) {
		std::size_t const slot = std::size_t(category);
		RTTIType const rtti = RTTI_Of(category);
		for (int index = 0; index < Type_Total(category); index++) {
			TechnoTypeClass const & type = Type_Of(category, index);
			if (type.IsInsignificant) {
				continue;
			}
			int const remaining = owned[rtti].Value(index);
			count[slot] += remaining;
			value[slot] += std::int64_t(remaining) * type.Cost;
			built[slot] += Built_Of(house, category).Value(index);
			lost[slot] += house->Stats.Lost[rtti].Value(index);
		}
	}

	std::size_t const building = std::size_t(ObjectCategory::BUILDING);
	std::size_t const infantry = std::size_t(ObjectCategory::INFANTRY);
	std::size_t const vehicle = std::size_t(ObjectCategory::VEHICLE);
	std::size_t const aircraft = std::size_t(ObjectCategory::AIRCRAFT);
	sample.Vehicles = count[vehicle];
	sample.Infantry = count[infantry];
	sample.Aircraft = count[aircraft];
	sample.Buildings = count[building];
	sample.ArmyValue = value[infantry] + value[vehicle] + value[aircraft];
	sample.BuildingValue = value[building];
	sample.UnitsBuilt = built[infantry] + built[vehicle] + built[aircraft];
	sample.BuildingsBuilt = built[building];
	sample.UnitsLost = lost[infantry] + lost[vehicle] + lost[aircraft];
	sample.BuildingsLost = lost[building];

	std::uint32_t units_killed = 0;
	std::uint32_t buildings_killed = 0;
	for (Launch::Message::HouseKills const & killed : kills) {
		units_killed += killed.Units;
		buildings_killed += killed.Buildings;
	}
	sample.UnitsKilled = units_killed;
	sample.BuildingsKilled = buildings_killed;
	return(sample);
}


Launch::HouseRole Role_Of(HouseClass const * house)
{
	if (house->Class->IsMultiplayPassive) {
		return(Launch::HouseRole::NEUTRAL);
	}
	if (house->IsObserver) {
		return(Launch::HouseRole::OBSERVER);
	}
	return(house->IsHuman || house->IsTakenOver ? Launch::HouseRole::HUMAN : Launch::HouseRole::COMPUTER);
}


bool Is_Playing(HouseClass const * house)
{
	return(!house->Class->IsMultiplayPassive && !house->IsObserver);
}


bool Is_Out(HouseClass const * house, Launch::ScenarioEnd end)
{
	return(house->IsDefeated || house->IsToLose || (house == PlayerPtr && end == Launch::ScenarioEnd::LOST));
}


bool Has_Enemy(HouseClass const * house, Launch::ScenarioEnd end)
{
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass const * other = Houses[index];
		if (other != house && Is_Playing(other) && !Is_Out(other, end) && !(house->Is_Ally(other) && other->Is_Ally(house))) {
			return(true);
		}
	}
	return(false);
}


Launch::GameOutcome Outcome_Of(HouseClass const * house, bool has_left, Launch::ScenarioEnd end)
{
	Launch::HouseEndType state;
	state.IsPlaying = Is_Playing(house);
	state.IsLocal = house == PlayerPtr;
	state.IsCampaign = Session.Type == GAME_NORMAL;
	state.HasLeft = has_left;
	state.CanWin = house->Should_Win() && !house->IsToLose;
	state.HasEnemy = Has_Enemy(house, end);
	return(Launch::House_Outcome(state, end));
}


Launch::Message::HouseStatistics Get_House_Statistics(HouseClass const * house, TypeCountersClass const & owned, Launch::ScenarioEnd end)
{
	bool const is_campaign = Session.Type == GAME_NORMAL;

	Launch::Message::HouseStatistics entry;
	entry.House = std::uint32_t(house->HeapID);
	// Houses without a player are all named "Computer".
	entry.Name = Text(is_campaign || house->Class->IsMultiplayPassive ? std::string(house->Class->Full_Name()) : Session.Shown_Name(house));
	entry.CountryName = Text(house->Class->Name());
	// Each color has two schemes. This is the reverse of Color_Index_To_Scheme.
	entry.Color = house->Scheme / 2;
	entry.Start = house->SpawnWaypoint >= 0 ? house->SpawnWaypoint : -1;
	entry.Role = Role_Of(house);
	for (int other = 0; other < Houses.Count(); other++) {
		if (Houses[other] != house && house->Is_Ally(Houses[other])) {
			entry.Allies.push_back(std::uint32_t(other));
		}
	}

	bool const has_quit = house->IsGiverUpper;
	// If the match was continued from a save without this player, IsTakenOver is the only sign.
	bool const has_left = has_quit || house->IsTakenOver || Session.Is_Player_Removed(house);
	if (has_quit || house->HasSurrendered) {
		entry.Leave = Launch::LeaveReason::RESIGNED;
	} else if (has_left) {
		entry.Leave = Launch::LeaveReason::DISCONNECTED;
	}
	entry.Outcome = Outcome_Of(house, has_left, end);

	bool const is_decided = end == Launch::ScenarioEnd::WON || end == Launch::ScenarioEnd::LOST;
	if (is_decided && !is_campaign && Is_Playing(house)) {
		ScoreLineType const line = Get_Score_Line(house);
		entry.ScoreLine = Launch::Message::ScoreLine{ line.Score, std::uint32_t(line.Kills), std::uint32_t(line.Losses), std::uint32_t(line.Economy), {} };
	}

	entry.Kills = Get_Kills(house);
	entry.Final = Get_Sample(house, owned, entry.Kills);

	for (CountKind kind : KINDS) {
		for (ObjectCategory category : CATEGORIES) {
			for (int index = 0; index < Type_Total(category); index++) {
				int const count = Type_Count(house, owned, kind, category, index);
				if (count > 0) {
					entry.Counts.push_back(Launch::Message::TypeCount{ kind, category, std::uint32_t(index), std::uint32_t(count), {} });
				}
			}
		}
	}

	for (int crate = 0; crate < CRATE_COUNT; crate++) {
		int const count = house->Stats.Crates.Value(crate);
		if (count > 0) {
			entry.Crates.push_back(Launch::Message::CrateCount{ CrateNames[crate], std::uint32_t(count), {} });
		}
	}
	return(entry);
}

}


/// <summary>
/// The time without pauses. Call this only during a game.
/// </summary>
std::uint64_t Launch::Elapsed_Micros(void)
{
	return(std::uint64_t(std::max(0, Scen->ElapsedTimer.Value())) * MICROS_PER_ELAPSED_TICK);
}


/// <summary>
/// Call this when the game has ended, but before its objects are deleted.
/// </summary>
/// <param name="every_type">If false, only the types that are in one of the counts are listed.</param>
Launch::Message::Statistics Launch::Get_Statistics(Launch::ScenarioEnd end, bool every_type)
{
	Launch::Message::Statistics statistics;

	std::vector<TypeCountersClass> const owned = Count_All_Owned();
	for (int index = 0; index < Houses.Count(); index++) {
		statistics.Houses.push_back(Get_House_Statistics(Houses[index], owned[index], end));
	}

	for (ObjectCategory category : CATEGORIES) {
		std::vector<bool> used(Type_Total(category), every_type);
		for (Launch::Message::HouseStatistics const & house : statistics.Houses) {
			for (Launch::Message::TypeCount const & count : house.Counts) {
				if (count.Category == category) {
					used[count.Index] = true;
				}
			}
		}
		for (std::size_t index = 0; index < used.size(); index++) {
			if (used[index]) {
				statistics.Types.push_back(Describe_Type(category, int(index)));
			}
		}
	}
	return(statistics);
}
