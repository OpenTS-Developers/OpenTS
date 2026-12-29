/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "aircraftspawner.h"

#include <algorithm>


AircraftSpawnerClass::AircraftSpawnerClass(int count) :
	Slots((std::size_t)std::max(count, 0)),
	Wave(WAVE_IDLE),
	LogicTimer(0),
	LaunchTimer(0),
	Target(nullptr),
	QueuedTarget(nullptr)
{
}


/// <summary>
/// Creates the aircraft of every empty slot at once, without waiting for its timer.
/// </summary>
void AircraftSpawnerClass::Fill(HostClass & host)
{
	for (SlotType & slot : Slots) {
		if (slot.Phase == SLOT_DEAD) {
			slot.Aircraft = host.Create();
			slot.Phase = slot.Aircraft != nullptr ? SLOT_DOCKED : SLOT_DEAD;
		}
	}
}


/// <summary>
/// Runs the spawner for one game frame. Arrivals are taken aboard every frame, because a landing
/// aircraft is low enough to dock for only a frame or two; everything else runs once per
/// SettingsType::LogicRate frames.
/// </summary>
void AircraftSpawnerClass::AI(HostClass & host, SettingsType const & settings)
{
	for (SlotType & slot : Slots) {
		if (slot.Phase != SLOT_RETURNING || May_Attack(host, slot) || !host.Is_Home(*slot.Aircraft)) continue;

		// Docking detaches the aircraft from every object, and the slot must not take that for a loss.
		AircraftClass * craft = slot.Aircraft;
		slot.Aircraft = nullptr;
		slot.Phase = SLOT_RELOADING;
		slot.Timer = settings.ReloadRate;
		if (host.Dock(*craft)) {
			slot.Aircraft = craft;
		} else {
			Empty_Slot(slot, settings.RegenRate);
		}
	}

	if (LogicTimer != 0) return;
	LogicTimer = std::max(settings.LogicRate, 1);

	if (QueuedTarget != nullptr) {
		Target = QueuedTarget;
		QueuedTarget = nullptr;
	}
	if (Target != nullptr && (host.Is_Disabled() || !Any_May_Attack(host))) {
		Abandon_Target();
	}

	for (SlotType & slot : Slots) {
		Slot_AI(host, settings, slot);
	}
	Wave_AI(host);
}


void AircraftSpawnerClass::Slot_AI(HostClass & host, SettingsType const & settings, SlotType & slot)
{
	switch (slot.Phase) {
		case SLOT_DOCKED:
			if (Wave == WAVE_LAUNCHING && Target != nullptr && LaunchTimer == 0 && host.Can_Launch(*slot.Aircraft)) {
				LaunchTimer = settings.LaunchRate;
				slot.Phase = SLOT_PREPARING;
				if (!host.Launch(*slot.Aircraft, Target) && slot.Phase == SLOT_PREPARING) {
					slot.Phase = SLOT_DOCKED;
				}
			}
			break;

		case SLOT_PREPARING:
			if (Target != nullptr) {
				host.Hold(*slot.Aircraft, Target);
			} else {
				slot.Phase = SLOT_RETURNING;
				host.Recall(*slot.Aircraft);
			}
			break;

		case SLOT_ATTACKING:
		case SLOT_RETURNING:
			if (May_Attack(host, slot)) {
				slot.Phase = SLOT_ATTACKING;
				host.Attack(*slot.Aircraft, Target);
			} else {
				slot.Phase = SLOT_RETURNING;
				host.Recall(*slot.Aircraft);
			}
			break;

		case SLOT_RELOADING:
			if (slot.Timer == 0) {
				host.Service(*slot.Aircraft);
				slot.Phase = SLOT_DOCKED;
			}
			break;

		case SLOT_DEAD:
			if (slot.Timer == 0) {
				slot.Aircraft = host.Create();
				if (slot.Aircraft != nullptr) slot.Phase = SLOT_DOCKED;
			}
			break;
	}
}


// A wave attacks together: nobody leaves until every aircraft that is not already attacking or
// destroyed is in the air.
void AircraftSpawnerClass::Wave_AI(HostClass & host)
{
	auto const any = [this](auto... phases) {
		return(std::any_of(Slots.begin(), Slots.end(), [=](SlotType const & slot) {return(((slot.Phase == phases) || ...));}));
	};

	switch (Wave) {
		case WAVE_IDLE:
			if (Target != nullptr) {
				if (host.In_Range(Target)) {
					Wave = WAVE_LAUNCHING;
				} else {
					Abandon_Target();
				}
			}
			break;

		case WAVE_LAUNCHING:
			if (Target == nullptr) {
				Wave = WAVE_IDLE;
			} else if (any(SLOT_PREPARING) && !any(SLOT_DOCKED, SLOT_RELOADING, SLOT_RETURNING)) {
				Wave = WAVE_COOLDOWN;
				for (SlotType & slot : Slots) {
					if (slot.Phase == SLOT_PREPARING) {
						slot.Phase = SLOT_ATTACKING;
						host.Attack(*slot.Aircraft, Target);
					}
				}
			}
			break;

		case WAVE_COOLDOWN:
			if (!any(SLOT_PREPARING, SLOT_ATTACKING, SLOT_RETURNING)) {
				Wave = WAVE_IDLE;
			}
			break;
	}
}


/// <summary>
/// Gives the spawner a target to take up at its next logic step. NULL withdraws an order that has
/// not been taken up yet and leaves the current attack alone.
/// </summary>
void AircraftSpawnerClass::Queue_Target(AbstractClass * target)
{
	QueuedTarget = target != Target ? target : nullptr;
}


/// <summary>
/// Drops every target. Aircraft in the air return at the next logic step.
/// </summary>
void AircraftSpawnerClass::Abandon_Target(void)
{
	Target = nullptr;
	QueuedTarget = nullptr;
	Wave = WAVE_IDLE;
}


/// <summary>
/// Lets go of the aircraft in the air and drops the target. The aircraft aboard stay.
/// </summary>
void AircraftSpawnerClass::Release_Airborne(HostClass & host, SettingsType const & settings)
{
	Abandon_Target();
	for (SlotType & slot : Slots) {
		if (slot.Aircraft != nullptr && !Is_Aboard(slot)) {
			AircraftClass * craft = slot.Aircraft;
			Empty_Slot(slot, settings.RegenRate);
			host.Release(*craft, false);
		}
	}
}


/// <summary>
/// Lets go of every aircraft and drops the target. An aircraft that was aboard is replaced at the
/// next logic step, one that was in the air after RegenRate.
/// </summary>
void AircraftSpawnerClass::Release_All(HostClass & host, SettingsType const & settings)
{
	Release_Airborne(host, settings);
	for (SlotType & slot : Slots) {
		if (slot.Aircraft != nullptr) {
			AircraftClass * craft = slot.Aircraft;
			Empty_Slot(slot, 0);
			host.Release(*craft, true);
		}
	}
}


/// <summary>
/// Empties the slot of an aircraft that is leaving the game.
/// </summary>
/// <returns>bool; Was it one of this spawner's aircraft?</returns>
bool AircraftSpawnerClass::Detach_Aircraft(AircraftClass const * craft, SettingsType const & settings)
{
	for (SlotType & slot : Slots) {
		if (slot.Aircraft != nullptr && slot.Aircraft == craft) {
			Empty_Slot(slot, settings.RegenRate);
			return(true);
		}
	}
	return(false);
}


void AircraftSpawnerClass::Detach_Target(AbstractClass const * target)
{
	if (Target == target) Target = nullptr;
	if (QueuedTarget == target) QueuedTarget = nullptr;
}


/// <summary>
/// Reports how many aircraft exist, wherever they are.
/// </summary>
int AircraftSpawnerClass::Active_Count(void) const
{
	return((int)std::count_if(Slots.begin(), Slots.end(), [](SlotType const & slot) {return(slot.Phase != SLOT_DEAD);}));
}


/// <summary>
/// Reports how many aircraft are aboard, including the ones still being rearmed.
/// </summary>
int AircraftSpawnerClass::Docked_Count(void) const
{
	return((int)std::count_if(Slots.begin(), Slots.end(), Is_Aboard));
}


bool AircraftSpawnerClass::Is_Aboard(SlotType const & slot)
{
	return(slot.Phase == SLOT_DOCKED || slot.Phase == SLOT_RELOADING);
}


void AircraftSpawnerClass::Empty_Slot(SlotType & slot, int delay)
{
	slot.Aircraft = nullptr;
	slot.Phase = SLOT_DEAD;
	slot.Timer = delay;
}


bool AircraftSpawnerClass::May_Attack(HostClass const & host, SlotType const & slot) const
{
	return(Target != nullptr && host.Has_Ammo(*slot.Aircraft) && host.Can_Attack(*slot.Aircraft, Target));
}


bool AircraftSpawnerClass::Any_May_Attack(HostClass const & host) const
{
	return(std::any_of(Slots.begin(), Slots.end(), [&](SlotType const & slot) {
		return(slot.Aircraft != nullptr && host.Can_Attack(*slot.Aircraft, Target));
	}));
}
