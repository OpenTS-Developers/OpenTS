/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests how an aircraft spawner launches, recovers, rearms and replaces its aircraft, how it lets go
// of them, and that a save taken at any point continues identically.
//
// Needs no game data.

#include "always.h"

#include "aircraftspawner.h"

#include "doctest/doctest.h"

#include <algorithm>
#include <cstring>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

int Frame = 0;

// The spawner handles both only by address, so the harness supplies its own.
class AbstractClass
{
	public:
		int ID = 0;
};

class AircraftClass
{
	public:
		enum OrderType {ORDER_NONE, ORDER_HOLD, ORDER_ATTACK, ORDER_RECALL};

		int ID = 0;
		bool Exists = true;
		bool Airborne = false;
		int Ammo = 2;
		// Frames of flight between the aircraft and its spawner.
		int Distance = 0;
		OrderType Order = ORDER_NONE;
};

namespace {

using Spawner = AircraftSpawnerClass;

constexpr int TARGET_DISTANCE = 30;
constexpr int FULL_AMMO = 2;


struct WorldClass final : public AircraftSpawnerClass::HostClass
{
	std::vector<std::unique_ptr<AircraftClass>> Crafts;
	Spawner Ship;
	Spawner::SettingsType Settings;
	bool Disabled = false;
	bool Reachable = true;
	bool CanLaunch = true;
	bool Attackable = true;
	bool LaunchFails = false;
	bool DockKills = false;
	std::string Log;

	explicit WorldClass(int count = 3) : Ship(count)
	{
		Settings.RegenRate = 200;
		Settings.ReloadRate = 60;
		Settings.LaunchRate = 20;
		Settings.LogicRate = 10;
	}

	virtual bool Is_Disabled(void) const override {return(Disabled);}
	virtual bool In_Range(AbstractClass *) const override {return(Reachable);}
	virtual bool Can_Launch(AircraftClass const &) const override {return(CanLaunch);}
	virtual bool Can_Attack(AircraftClass const &, AbstractClass *) const override {return(Attackable);}
	virtual bool Has_Ammo(AircraftClass const & craft) const override {return(craft.Ammo > 0);}
	virtual bool Is_Home(AircraftClass const & craft) const override {return(craft.Distance == 0);}

	virtual AircraftClass * Create(void) override
	{
		Crafts.push_back(std::make_unique<AircraftClass>());
		Crafts.back()->ID = (int)Crafts.size();
		Note("create", *Crafts.back());
		return(Crafts.back().get());
	}

	virtual bool Launch(AircraftClass & craft, AbstractClass *) override
	{
		REQUIRE(craft.Exists);
		REQUIRE(!craft.Airborne);
		if (LaunchFails) return(false);
		craft.Airborne = true;
		craft.Distance = 1;
		craft.Order = AircraftClass::ORDER_HOLD;
		Note("launch", craft);
		return(true);
	}

	virtual void Hold(AircraftClass & craft, AbstractClass *) override {Give(craft, AircraftClass::ORDER_HOLD);}
	virtual void Attack(AircraftClass & craft, AbstractClass *) override {Give(craft, AircraftClass::ORDER_ATTACK);}
	virtual void Recall(AircraftClass & craft) override {Give(craft, AircraftClass::ORDER_RECALL);}

	virtual bool Dock(AircraftClass & craft) override
	{
		REQUIRE(craft.Airborne);
		craft.Airborne = false;
		craft.Order = AircraftClass::ORDER_NONE;
		// Leaving the map detaches an aircraft from every object, its spawner included.
		CHECK(!Ship.Detach_Aircraft(&craft, Settings));
		Note("dock", craft);
		craft.Exists = !DockKills;
		return(craft.Exists);
	}

	virtual void Service(AircraftClass & craft) override
	{
		REQUIRE(!craft.Airborne);
		craft.Ammo = FULL_AMMO;
		Note("service", craft);
	}

	virtual void Release(AircraftClass & craft, bool docked) override
	{
		REQUIRE(craft.Exists);
		CHECK(docked == !craft.Airborne);
		CHECK(!Ship.Detach_Aircraft(&craft, Settings));
		craft.Exists = false;
		Note(docked ? "remove" : "crash", craft);
	}

	void Give(AircraftClass & craft, AircraftClass::OrderType order)
	{
		REQUIRE(craft.Exists);
		REQUIRE(craft.Airborne);
		craft.Order = order;
	}

	void Note(char const * what, AircraftClass const & craft)
	{
		Log += std::to_string(Frame) + " " + what + " " + std::to_string(craft.ID) + "\n";
	}

	// Shoots an aircraft down the way the game does, by detaching it from every object.
	void Destroy(int slot)
	{
		AircraftClass * craft = Ship.All_Slots()[(std::size_t)slot].Aircraft;
		REQUIRE(craft != nullptr);
		craft->Exists = false;
		CHECK(Ship.Detach_Aircraft(craft, Settings));
	}

	void Run(int frames)
	{
		for (int index = 0; index < frames; index++) {
			Ship.AI(*this, Settings);
			for (auto & craft : Crafts) {
				if (!craft->Exists || !craft->Airborne) continue;
				if (craft->Order == AircraftClass::ORDER_RECALL) {
					craft->Distance = std::max(craft->Distance - 1, 0);
				} else if (craft->Order == AircraftClass::ORDER_ATTACK) {
					if (craft->Distance < TARGET_DISTANCE) {
						craft->Distance++;
					} else if (craft->Ammo > 0 && Frame % 5 == 0) {
						craft->Ammo--;
						Note("shoot", *craft);
					}
				}
			}
			Check();
			Frame++;
		}
	}

	// Every aircraft in the world belongs to exactly one slot, and every slot agrees with it.
	void Check(void) const
	{
		int held = 0;
		for (Spawner::SlotType const & slot : Ship.All_Slots()) {
			bool const empty = slot.Phase == Spawner::SLOT_DEAD;
			REQUIRE((slot.Aircraft == nullptr) == empty);
			if (empty) continue;
			held++;
			REQUIRE(slot.Aircraft->Exists);
			bool const aboard = slot.Phase == Spawner::SLOT_DOCKED || slot.Phase == Spawner::SLOT_RELOADING;
			REQUIRE(slot.Aircraft->Airborne == !aboard);
		}
		REQUIRE(held == Alive());
		REQUIRE(held == Ship.Active_Count());
	}

	int Alive(void) const
	{
		return((int)std::count_if(Crafts.begin(), Crafts.end(), [](auto const & craft) {return(craft->Exists);}));
	}

	int Airborne(void) const
	{
		return((int)std::count_if(Crafts.begin(), Crafts.end(), [](auto const & craft) {return(craft->Exists && craft->Airborne);}));
	}

	int Count(Spawner::SlotPhaseType phase) const
	{
		auto const & slots = Ship.All_Slots();
		return((int)std::count_if(slots.begin(), slots.end(), [=](Spawner::SlotType const & slot) {return(slot.Phase == phase);}));
	}

	bool Run_Until(Spawner::SlotPhaseType phase, int count, int limit = 2000)
	{
		while (Count(phase) != count && limit-- > 0) Run(1);
		return(Count(phase) == count);
	}

	int Events(char const * what) const
	{
		std::string const text = std::string(" ") + what + " ";
		int count = 0;
		for (std::size_t at = Log.find(text); at != std::string::npos; at = Log.find(text, at + 1)) count++;
		return(count);
	}
};


// Timers record the frame they are made in, so the clock is reset before the world exists.
struct ClockReset
{
	ClockReset(void) {Frame = 0;}
};


struct SpawnerFixture : ClockReset
{
	SpawnerFixture(void) {World.Ship.Fill(World);}

	WorldClass World;
	AbstractClass Target;
	AbstractClass Other;
};


// Carries plain values as bytes and pointers as identities, as the save stream does.
class FakeStreamClass
{
	public:
		FakeStreamClass(bool loading, std::vector<AircraftClass *> crafts, std::vector<AbstractClass *> targets) :
			Loading(loading), Crafts(std::move(crafts)), Targets(std::move(targets)) {}

		template<typename T>
		void Serialize(T & value)
		{
			if constexpr (requires {value.Serialize(*this);}) {
				value.Serialize(*this);
			} else {
				static_assert(std::is_trivially_copyable_v<T> && !std::is_pointer_v<T>);
				if (Loading) {
					REQUIRE(Cursor + sizeof(T) <= Buffer.size());
					std::memcpy(&value, Buffer.data() + Cursor, sizeof(T));
					Cursor += sizeof(T);
				} else {
					unsigned char const * bytes = (unsigned char const *)&value;
					Buffer.insert(Buffer.end(), bytes, bytes + sizeof(T));
				}
			}
		}

		template<typename T>
		void Serialize(std::vector<T> & value)
		{
			int count = (int)value.size();
			Serialize(count);
			if (Loading) value.assign((std::size_t)count, T());
			for (T & element : value) Serialize(element);
		}

		void Serialize(AircraftClass * & value) {Pointer(value, Crafts);}
		void Serialize(AbstractClass * & value) {Pointer(value, Targets);}

		std::vector<unsigned char> Buffer;
		std::size_t Cursor = 0;

	private:
		template<typename T>
		void Pointer(T * & value, std::vector<T *> const & all)
		{
			int id = value != nullptr ? value->ID : 0;
			Serialize(id);
			if (!Loading) return;
			value = nullptr;
			for (T * candidate : all) {
				if (id != 0 && candidate->ID == id) value = candidate;
			}
		}

		bool Loading;
		std::vector<AircraftClass *> Crafts;
		std::vector<AbstractClass *> Targets;
};


std::vector<AircraftClass *> Craft_List(WorldClass const & world)
{
	std::vector<AircraftClass *> list;
	for (auto const & craft : world.Crafts) list.push_back(craft.get());
	return(list);
}

}


TEST_CASE_FIXTURE(SpawnerFixture, "a new spawner has all its aircraft aboard and launches none without a target")
{
	CHECK(World.Ship.Active_Count() == 3);
	CHECK(World.Ship.Docked_Count() == 3);
	World.Run(500);
	CHECK(World.Events("create") == 3);
	CHECK(World.Events("launch") == 0);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a spawner of no aircraft does nothing")
{
	for (int count : {0, -4}) {
		WorldClass empty(count);
		empty.Ship.Fill(empty);
		empty.Ship.Queue_Target(&Target);
		empty.Run(100);
		CHECK(empty.Ship.Active_Count() == 0);
		CHECK(empty.Ship.Current_Target() == nullptr);
		CHECK(empty.Log.empty());
	}
}


TEST_CASE_FIXTURE(SpawnerFixture, "the wave launches one aircraft per launch interval and attacks together")
{
	World.Ship.Queue_Target(&Target);
	std::vector<int> launches;
	while (World.Count(Spawner::SLOT_ATTACKING) == 0 && Frame < 1000) {
		int const before = World.Airborne();
		World.Run(1);
		if (World.Airborne() != before) launches.push_back(Frame - 1);
	}
	REQUIRE(launches.size() == 3);
	CHECK(launches[1] - launches[0] == 20);
	CHECK(launches[2] - launches[1] == 20);
	CHECK(World.Count(Spawner::SLOT_ATTACKING) == 3);
	CHECK(World.Ship.Wave_Phase() == Spawner::WAVE_COOLDOWN);
}


TEST_CASE_FIXTURE(SpawnerFixture, "none are aboard from the last launch until the first aircraft docks")
{
	CHECK(World.Ship.Docked_Count() == 3);

	World.Ship.Queue_Target(&Target);
	while (World.Events("launch") < 3 && Frame < 2000) {
		CHECK(World.Ship.Docked_Count() > 0);
		World.Run(1);
	}
	REQUIRE(World.Events("launch") == 3);

	while (World.Events("dock") == 0 && Frame < 2000) {
		CHECK(World.Ship.Docked_Count() == 0);
		World.Run(1);
	}
	REQUIRE(World.Events("dock") > 0);
	CHECK(World.Ship.Docked_Count() == World.Events("dock"));
}


TEST_CASE_FIXTURE(SpawnerFixture, "aircraft out of ammunition return, rearm and are launched again")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_RELOADING, 3));
	int const docked = Frame - 1;
	while (World.Events("service") == 0) World.Run(1);
	CHECK(Frame - 1 - docked >= 60);
	CHECK(Frame - 1 - docked < 70);
	CHECK(World.Events("shoot") >= FULL_AMMO);

	World.Run(3000);
	CHECK(World.Events("launch") > 6);
	CHECK(World.Events("create") == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "aircraft return when the target disappears")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	World.Run(15);

	World.Ship.Detach_Target(&Other);
	CHECK(World.Ship.Current_Target() == &Target);
	World.Ship.Detach_Target(&Target);
	CHECK(World.Ship.Current_Target() == nullptr);

	World.Run(200);
	CHECK(World.Ship.Docked_Count() == 3);
	CHECK(World.Events("shoot") == 0);
	CHECK(World.Ship.Wave_Phase() == Spawner::WAVE_IDLE);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a target that disappears before it is taken up is forgotten")
{
	World.Ship.Queue_Target(&Target);
	World.Ship.Detach_Target(&Target);
	World.Run(100);
	CHECK(World.Events("launch") == 0);
}


TEST_CASE_FIXTURE(SpawnerFixture, "losing the target during launch brings back the aircraft already in the air")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_PREPARING, 1));
	World.Ship.Detach_Target(&Target);
	World.Run(200);
	CHECK(World.Events("launch") == 1);
	CHECK(World.Ship.Docked_Count() == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a stop order recalls every aircraft and withdraws a queued target")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	World.Ship.Queue_Target(&Other);
	World.Ship.Abandon_Target();
	World.Run(11);
	CHECK(World.Count(Spawner::SLOT_ATTACKING) == 0);
	World.Run(200);
	CHECK(World.Ship.Docked_Count() == 3);
	CHECK(World.Events("launch") == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "clearing the firing order leaves the attack in progress alone")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	World.Ship.Queue_Target(nullptr);
	World.Run(20);
	CHECK(World.Ship.Current_Target() == &Target);
	CHECK(World.Count(Spawner::SLOT_ATTACKING) == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a new target redirects the aircraft in the air")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	World.Ship.Queue_Target(&Other);
	World.Run(11);
	CHECK(World.Ship.Current_Target() == &Other);
	CHECK(World.Count(Spawner::SLOT_ATTACKING) == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a target out of range or that no aircraft can hit is dropped")
{
	SUBCASE("out of range") {World.Reachable = false;}
	SUBCASE("cannot be hit") {World.Attackable = false;}
	SUBCASE("spawner disabled") {World.Disabled = true;}
	World.Ship.Queue_Target(&Target);
	World.Run(100);
	CHECK(World.Ship.Current_Target() == nullptr);
	CHECK(World.Events("launch") == 0);
}


TEST_CASE_FIXTURE(SpawnerFixture, "disabling the spawner recalls its aircraft and they still dock")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	World.Disabled = true;
	World.Run(200);
	CHECK(World.Ship.Docked_Count() == 3);
	World.Ship.Queue_Target(&Target);
	World.Run(200);
	CHECK(World.Events("launch") == 3);

	World.Disabled = false;
	World.Ship.Queue_Target(&Target);
	CHECK(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	CHECK(World.Events("launch") == 6);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a blocked launch waits and a failed one leaves the aircraft aboard")
{
	SUBCASE("blocked") {World.CanLaunch = false;}
	SUBCASE("failed") {World.LaunchFails = true;}
	World.Ship.Queue_Target(&Target);
	World.Run(200);
	CHECK(World.Airborne() == 0);
	CHECK(World.Ship.Docked_Count() == 3);

	World.CanLaunch = true;
	World.LaunchFails = false;
	CHECK(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
}


TEST_CASE_FIXTURE(SpawnerFixture, "a destroyed aircraft is replaced after the regeneration delay")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	World.Destroy(1);
	int const lost = Frame;
	CHECK(World.Ship.Active_Count() == 2);
	while (World.Events("create") == 3 && Frame < lost + 1000) World.Run(1);
	CHECK(Frame - 1 - lost >= 200);
	CHECK(Frame - 1 - lost < 210);
	World.Run(1000);
	CHECK(World.Events("create") == 4);
	CHECK(World.Ship.Active_Count() == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a wave does not wait for a destroyed aircraft")
{
	World.Settings.RegenRate = 100000;
	World.Destroy(0);
	World.Ship.Queue_Target(&Target);
	CHECK(World.Run_Until(Spawner::SLOT_ATTACKING, 2, 200));
}


TEST_CASE_FIXTURE(SpawnerFixture, "a spawner that lost every aircraft drops its target")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	for (int slot = 0; slot < 3; slot++) World.Destroy(slot);
	CHECK(World.Ship.Active_Count() == 0);
	World.Run(20);
	CHECK(World.Ship.Current_Target() == nullptr);
	CHECK(World.Ship.Wave_Phase() == Spawner::WAVE_IDLE);
	World.Run(400);
	CHECK(World.Ship.Active_Count() == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "an aircraft lost while docking is replaced")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_ATTACKING, 3));
	World.Ship.Abandon_Target();
	World.DockKills = true;
	World.Run(100);
	CHECK(World.Events("dock") == 3);
	CHECK(World.Ship.Active_Count() == 0);
	World.Run(300);
	CHECK(World.Ship.Active_Count() == 3);
}


TEST_CASE_FIXTURE(SpawnerFixture, "releasing the airborne aircraft keeps the ones aboard")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_PREPARING, 2));
	World.Ship.Release_Airborne(World, World.Settings);
	CHECK(World.Events("crash") == 2);
	CHECK(World.Events("remove") == 0);
	CHECK(World.Ship.Docked_Count() == 1);
	CHECK(World.Ship.Active_Count() == 1);
	CHECK(World.Ship.Current_Target() == nullptr);
}


TEST_CASE_FIXTURE(SpawnerFixture, "releasing every aircraft leaves none behind and repeating it does nothing")
{
	World.Ship.Queue_Target(&Target);
	REQUIRE(World.Run_Until(Spawner::SLOT_PREPARING, 1));
	World.Ship.Release_All(World, World.Settings);
	CHECK(World.Alive() == 0);
	CHECK(World.Ship.Active_Count() == 0);
	CHECK(World.Events("crash") == 1);
	CHECK(World.Events("remove") == 2);
	std::string const log = World.Log;
	World.Ship.Release_All(World, World.Settings);
	CHECK(World.Log == log);

	// A captured spawner keeps running and replaces what was aboard first.
	World.Run(20);
	CHECK(World.Ship.Active_Count() == 2);
	World.Run(200);
	CHECK(World.Ship.Active_Count() == 3);
	CHECK(World.Events("launch") == 1);
}


TEST_CASE_FIXTURE(SpawnerFixture, "a save taken at any frame continues identically with the same aircraft")
{
	Target.ID = 1;
	Other.ID = 2;

	// The wave launches, attacks and rearms; one aircraft is lost on the way and regenerates.
	static constexpr int FRAMES = 700;
	static constexpr int LOSS = 80;
	bool seen[Spawner::SLOT_DEAD + 1] = {};

	World.Ship.Queue_Target(&Target);
	for (int at = 0; at < FRAMES; at++) {
		if (at == LOSS) World.Destroy(0);
		if (at == LOSS + 5) World.Ship.Queue_Target(&Other);
		for (Spawner::SlotType const & slot : World.Ship.All_Slots()) seen[slot.Phase] = true;

		FakeStreamClass save(false, {}, {});
		World.Ship.Serialize(save);

		int const frame = Frame;
		WorldClass loaded(0);
		loaded.Settings = World.Settings;
		for (auto const & craft : World.Crafts) loaded.Crafts.push_back(std::make_unique<AircraftClass>(*craft));
		FakeStreamClass load(true, Craft_List(loaded), {&Target, &Other});
		load.Buffer = save.Buffer;
		loaded.Ship.Serialize(load);
		REQUIRE(load.Cursor == load.Buffer.size());
		loaded.Check();

		std::size_t const logged = World.Log.size();
		loaded.Run(1);
		Frame = frame;
		World.Run(1);
		REQUIRE(loaded.Log == World.Log.substr(logged));

		FakeStreamClass first(false, {}, {});
		FakeStreamClass second(false, {}, {});
		World.Ship.Serialize(first);
		loaded.Ship.Serialize(second);
		REQUIRE(first.Buffer == second.Buffer);
		REQUIRE(World.Alive() == loaded.Alive());
	}

	for (bool phase : seen) CHECK(phase);
}
