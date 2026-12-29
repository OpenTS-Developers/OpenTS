/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "aircraftspawner.h"

class CellClass;
class TechnoClass;


// Carries out a spawner's decisions on the map for the object that owns it.
class AircraftSpawnerHostClass final : public AircraftSpawnerClass::HostClass
{
	public:
		explicit AircraftSpawnerHostClass(TechnoClass & owner) : Owner(owner) {}

		AircraftSpawnerClass::SettingsType Settings(void) const;

		static bool Is_Over(TechnoClass const & owner, CellClass const & cell);

		virtual bool Is_Disabled(void) const override;
		virtual bool In_Range(AbstractClass * target) const override;
		virtual bool Can_Launch(AircraftClass const & craft) const override;
		virtual bool Can_Attack(AircraftClass const & craft, AbstractClass * target) const override;
		virtual bool Has_Ammo(AircraftClass const & craft) const override;
		virtual bool Is_Home(AircraftClass const & craft) const override;

		virtual AircraftClass * Create(void) override;
		virtual bool Launch(AircraftClass & craft, AbstractClass * target) override;
		virtual void Hold(AircraftClass & craft, AbstractClass * target) override;
		virtual void Attack(AircraftClass & craft, AbstractClass * target) override;
		virtual void Recall(AircraftClass & craft) override;
		virtual bool Dock(AircraftClass & craft) override;
		virtual void Service(AircraftClass & craft) override;
		virtual void Release(AircraftClass & craft, bool docked) override;

	private:
		int Weapon_Slot(void) const;
		static void Fly_To(AircraftClass & craft, CellClass & cell);

		TechnoClass & Owner;
};
