/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "aircraftspawnerhost.h"

#include "_map.h"
#include "aircraft.h"
#include "airctype.h"
#include "building.h"
#include "ccrand.h"
#include "cell.h"
#include "crc.h"
#include "inline.h"
#include "ion.h"
#include "loco.h"
#include "map.h"
#include "scenario.h"
#include "techno.h"
#include "techtype.h"
#include "weapon.h"

#include <algorithm>


// How far above its spawner, in leptons, an aircraft is taken aboard.
static constexpr int DOCKING_HEIGHT = 20;

// How far above the weapon's muzzle an aircraft appears, in leptons.
static constexpr int LAUNCH_HEIGHT = 10;


AircraftSpawnerClass::SettingsType AircraftSpawnerHostClass::Settings(void) const
{
	TechnoTypeClass const & type = *Owner.TClass;

	AircraftSpawnerClass::SettingsType settings;
	settings.RegenRate = type.SpawnRegenRate;
	settings.ReloadRate = type.SpawnReloadRate;
	settings.LaunchRate = type.SpawnSpawnRate;
	settings.LogicRate = type.SpawnLogicRate;
	return(settings);
}


/// <summary>
/// Reports whether the cell is one the owner stands on.
/// </summary>
bool AircraftSpawnerHostClass::Is_Over(TechnoClass const & owner, CellClass const & cell)
{
	if (owner.RTTI == RTTI_BUILDING) {
		return((TechnoClass const *)cell.Cell_Building() == &owner);
	}
	return(cell.CellID == owner.PositionCoord.As_Cell());
}


// The lowest weapon slot that fires aircraft, or -1.
int AircraftSpawnerHostClass::Weapon_Slot(void) const
{
	for (int which = 0; which < Owner.Weapon_Slot_Count(); which++) {
		WeaponTypeClass const * weapon = Owner.Get_Class_Weapon_Data(which)->Weapon;
		if (weapon != NULL && weapon->IsSpawner && !weapon->IsNeverUse) return(which);
	}
	return(-1);
}


bool AircraftSpawnerHostClass::Is_Disabled(void) const
{
	return(Owner.Is_Immobilized());
}


bool AircraftSpawnerHostClass::In_Range(AbstractClass * target) const
{
	int const which = Weapon_Slot();
	return(which != -1 && Owner.In_Range(target, which));
}


/// <summary>
/// Reports whether the aircraft can take off. An ion storm holds it back when the weapon has
/// IonSensitive=yes, and also when the storm would bring the aircraft itself down.
/// </summary>
bool AircraftSpawnerHostClass::Can_Launch(AircraftClass const & craft) const
{
	int const which = Weapon_Slot();
	if (which == -1) return(false);

	if (IonStormClass::Is_Ion_Storm_Active()) {
		if (Owner.Get_Class_Weapon_Data(which)->Weapon->IsIonSensitive) return(false);
		if (craft.Locomotion->Is_Ion_Sensitive()) return(false);
	}
	return(true);
}


/// <summary>
/// Reports whether the aircraft has a weapon for the target. An aircraft never attacks a target that
/// is in the air.
/// </summary>
bool AircraftSpawnerHostClass::Can_Attack(AircraftClass const & craft, AbstractClass * target) const
{
	return(craft.PrimaryWeapon != NULL && !target->In_Air() && !craft.May_Never_Hit(target));
}


// Ammunition is spent when a salvo starts, so this keeps the last salvo going to its end.
bool AircraftSpawnerHostClass::Has_Ammo(AircraftClass const & craft) const
{
	return(craft.Has_Ammo_Remaining());
}


/// <summary>
/// Reports whether the aircraft is over its spawner and low enough to be taken aboard: down to the
/// spawner's height, or as low as the ground or the bridge above the spawner lets it get. A spawner
/// in the air only needs the aircraft within a cell of it, because one that keeps flying stays just
/// ahead of an aircraft that follows it.
/// </summary>
bool AircraftSpawnerHostClass::Is_Home(AircraftClass const & craft) const
{
	Coord const coord = craft.PositionCoord;
	CellClass const & cell = Map[coord];
	bool const over = Owner.In_Air() ? craft.Planar_Distance(&Owner) <= CELL_LEPTON : Is_Over(Owner, cell);
	if (!over) return(false);

	int floor = Map.Get_Height_GL(coord);
	if (cell.IsUnderBridge) floor += BRIDGE_LEPTON_HEIGHT;
	return(coord.Z <= std::max(floor, (int)Coord(Owner.PositionCoord).Z) + DOCKING_HEIGHT);
}


AircraftClass * AircraftSpawnerHostClass::Create(void)
{
	if (!Owner.TClass->Has_Aircraft_Spawner()) return(NULL);

	AircraftClass * craft = new AircraftClass(Owner.TClass->Spawns, Owner.House);
	craft->SpawnOwner = &Owner;
	craft->IsTeamRecruitable = false;
	craft->IsAutocreateRecruitable = false;
	return(craft);
}


/// <summary>
/// Puts an aircraft on the map at the weapon's muzzle and sends it to the gathering cell.
/// </summary>
/// <returns>bool; Is the aircraft on the map?</returns>
bool AircraftSpawnerHostClass::Launch(AircraftClass & craft, AbstractClass * target)
{
	int const which = Weapon_Slot();
	Coord coord = Owner.Fire_Coord(which);

	int const spread = Owner.TClass->MaxRandomSpawnOffset;
	if (spread > 0) {
		Coord moved = coord;
		moved.X += Random_Pick(0, spread);
		moved.Y += Random_Pick(0, spread);
		if (Map.In_Radar(moved)) coord = moved;
	}
	coord.Z = std::max(coord.Z, Map.Get_Height_GL(coord)) + LAUNCH_HEIGHT;

	// The old locomotor is still in the landing that docked the aircraft.
	craft.Locomotion = Create_Locomotor(craft.Class->Locomotor);
	craft.Locomotion->Link_To_Object(&craft);
	craft.IsOnBridge = false;
	craft.Clear_Active_Salvo();

	if (!craft.Unlimbo(coord, Owner.PrimaryFacing.Current().As_Dir256())) return(false);
	if (!craft.IsActive) return(false);

	// Limbo and movement take the aircraft's threat and presence away from this cell.
	craft.LastAdjacencyCell = craft.PositionCell;

	WeaponTypeClass const * weapon = Owner.Get_Class_Weapon_Data(which)->Weapon;
	if (weapon->Sound.Count() > 0) {
		Sound_Effect((VocType)weapon->Sound.Pick(Owner.SoundRandomSeed), coord);
	}

	Hold(craft, target);
	return(true);
}


/// <summary>
/// Keeps the aircraft in the air beside its spawner. Having the target already is what stops it from
/// landing in the gathering cell.
/// </summary>
void AircraftSpawnerHostClass::Hold(AircraftClass & craft, AbstractClass * target)
{
	craft.Assign_Target(target);

	CellClass & below = Map[Owner.Center_Coord()];
	CellClass & beside = below.Adjacent_Cell(FACING_S);
	Fly_To(craft, Map.In_Local_Radar(&beside) ? beside : below);
}


void AircraftSpawnerHostClass::Attack(AircraftClass & craft, AbstractClass * target)
{
	craft.Assign_Target(target);
	craft.Assign_Mission(MISSION_ATTACK);
}


/// <summary>
/// Sends the aircraft home. An aircraft slows down as it nears its destination and so never catches
/// up with a spawner that is flying itself; heading for a point that far ahead keeps it at full speed.
/// </summary>
void AircraftSpawnerHostClass::Recall(AircraftClass & craft)
{
	craft.Assign_Target(NULL);

	Coord home = Owner.Center_Coord();
	if (Owner.In_Air() && Owner.Is_Foot() && ((FootClass const &)Owner).Locomotion->Is_Moving_Now()) {
		Coord const ahead = Move_Coord(home, Owner.PrimaryFacing.Current(), craft.Class->SlowdownDistance);
		if (Map.In_Local_Radar(ahead)) home = ahead;
	}
	Fly_To(craft, Map[home]);
}


// Repeating an order the aircraft is already carrying out would restart its approach.
void AircraftSpawnerHostClass::Fly_To(AircraftClass & craft, CellClass & cell)
{
	bool const moving = craft.CurrentMission == MISSION_MOVE || craft.MissionQueue == MISSION_MOVE;
	if (!moving || craft.Locomotion->Destination().As_Cell() != cell.CellID) {
		craft.Assign_Mission(MISSION_MOVE);
		craft.Assign_Destination(&cell);
	}
}


bool AircraftSpawnerHostClass::Dock(AircraftClass & craft)
{
	craft.Assign_Target(NULL);
	craft.Limbo();
	return(craft.IsActive && craft.IsInLimbo);
}


void AircraftSpawnerHostClass::Service(AircraftClass & craft)
{
	craft.Ammo = craft.Class->MaxAmmo;
	craft.Strength = craft.Class->MaxStrength;
}


/// <summary>
/// Disposes of an aircraft that has lost its spawner: it crashes when it is flying and is removed
/// when it is aboard or on the ground.
/// </summary>
void AircraftSpawnerHostClass::Release(AircraftClass & craft, bool docked)
{
	craft.SpawnOwner = NULL;
	if (docked || !craft.Crash(NULL)) {
		craft.Delete_Me();
	}
}


void AircraftSpawnerClass::Compute_CRC(CRCEngine & crc) const
{
	crc((int)Slots.size());
	for (SlotType const & slot : Slots) {
		crc((int)slot.Phase);
		crc((int)slot.Timer);
		if (slot.Aircraft != nullptr) crc(slot.Aircraft->Fetch_ID());
	}
	crc((int)Wave);
	crc((int)LogicTimer);
	crc((int)LaunchTimer);
	if (Target != nullptr) crc(Target->Fetch_ID());
	if (QueuedTarget != nullptr) crc(QueuedTarget->Fetch_ID());
}
