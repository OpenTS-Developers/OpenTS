/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#pragma once

#include "abstype.h"

#include "action.hh"
#include "overlay.hh"
#include "super.hh"
#include "vox.hh"

class BuildingTypeClass;
class SuperWeaponTypeClass;
class ShapeSet;
class WeaponTypeClass;

class SuperWeaponTypeClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:
		SuperWeaponTypeClass(char const * ininame = NULL);
		virtual ~SuperWeaponTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual int Fetch_Heap_ID(void) const override;

		virtual bool Read_INI(CCINIClass const & ini) override;

		virtual ActionType What_Action(Cell const & cell, ObjectClass * object);

		static SuperWeaponTypeClass * Find_Or_Make(const char * name);
		static SuperWeaponTypeClass * From_Action(ActionType action);
		static SuperWeaponType From_Name(char const * name);

	public:
		SuperWeaponType HeapID;

		WeaponTypeClass const * Weapon;

		VoxType VoxRecharge;
		VoxType VoxCharging;
		VoxType VoxImpatient;
		VoxType VoxSuspend;

		int RechargeTime;	// In frames. The INI file has minutes.

		SuperWeaponType Type;

		ShapeSet const * CameoData;

		int CameoSortOrder;

		ActionType Action;

		// The house must own this building, too, before another building provides the superweapon.
		BuildingTypeClass const * AuxBuilding;

		TStringID<24> SidebarImage;

		// Drains while it is active, like the firestorm defense. The player can switch it off
		// early.
		bool UseChargeDrain;

		bool IsPowered;

		// Doesn't charge by itself. Something has to call SuperClass::Recharge.
		bool IsManualControl;

		std::string Description;
};

SuperWeaponType Special_From_Name(char const * name);
