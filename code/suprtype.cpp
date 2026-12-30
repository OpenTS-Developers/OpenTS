/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "suprtype.h"

#include "_map.h"
#include "_mixfile.h"
#include "building.h"
#include "builtype.h"
#include "cell.h"
#include "findmake.h"
#include "globals.h"
#include "mixfile.h"
#include "mouse.h"
#include "savestream.h"
#include "sun.h"
#include "super.h"
#include "swizzle.h"
#include "weapon.h"


/// <summary>
/// Finds the superweapon behavior for the INI key Type. Use SuperWeaponTypeClass::From_Name to find
/// a superweapon by its section name.
/// </summary>
SuperWeaponType Special_From_Name(char const * name)
{
	static const char * _names[SUPER_COUNT] = {
		"MultiMissile",
		"EMPulse",
		"Firestorm",
		"IonCannon",
		"HunterSeeker",
		"ChemMissile",
		"DropPod"
	};

	for (int i = SUPER_FIRST; i < SUPER_COUNT; i++) {
		if (strcmpi(_names[i], name) == 0) {
			return(SuperWeaponType)(i);
		}
	}
	return(SUPER_NONE);
}


SuperWeaponTypeClass::SuperWeaponTypeClass(char const * ininame) :
	BASECLASS(ininame),
	VoxRecharge(VOX_NONE),
	VoxCharging(VOX_NONE),
	VoxImpatient(VOX_NONE),
	VoxSuspend(VOX_NONE),
	Type(SUPER_NONE),
	Weapon(NULL),
	RechargeTime(4500),
	CameoData(NULL),
	CameoSortOrder(0),
	Action(ACTION_NONE),
	AuxBuilding(NULL),
	SidebarImage(),
	UseChargeDrain(false),
	IsPowered(true),
	IsManualControl(false),
	Description("")
{
	Create_ID();
	HeapID = (SuperWeaponType)SuperWeaponTypes.Count();
	SuperWeaponTypes.Add(this);
	SidebarImage = IniName;
}


SuperWeaponTypeClass::~SuperWeaponTypeClass(void)
{
	SuperWeaponTypes.Delete(this);
}


ClassID SuperWeaponTypeClass::Class_ID(void) const
{
	return(ClassID_SuperWeaponTypeClass);
}


void SuperWeaponTypeClass::Post_Load(void)
{
	BASECLASS::Post_Load();

	char fullname[_MAX_FNAME+_MAX_EXT];
	_makepath(fullname, NULL, NULL, SidebarImage, ".SHP");
	CameoData = (ShapeSet *)MFCD::Retrieve(fullname);
	if (CameoData == NULL) {
		CameoData = (ShapeSet *)MFCD::Retrieve("XXICON.SHP");
	}
}


void SuperWeaponTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(HeapID);
	stream.Serialize(Weapon);
	stream.Serialize(VoxRecharge);
	stream.Serialize(VoxCharging);
	stream.Serialize(VoxImpatient);
	stream.Serialize(VoxSuspend);
	stream.Serialize(RechargeTime);
	stream.Serialize(Type);
	stream.Serialize(CameoSortOrder);
	stream.Serialize(Action);
	stream.Serialize(AuxBuilding);
	stream.Serialize(SidebarImage);
	stream.Serialize(UseChargeDrain);
	stream.Serialize(IsPowered);
	stream.Serialize(IsManualControl);
	stream.Serialize(Description);
}


RTTIType SuperWeaponTypeClass::Fetch_RTTI(void) const
{
	return(RTTI_SUPERWEAPONTYPE);
}


void SuperWeaponTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(HeapID);
	if (Weapon != NULL) crc(Weapon->Fetch_ID());
	crc(RechargeTime);
	crc(Type);
	crc(Action);
	if (AuxBuilding != NULL) crc(AuxBuilding->Fetch_ID());
	crc(UseChargeDrain);
	crc(IsPowered);
	crc(IsManualControl);
}


int SuperWeaponTypeClass::Fetch_Heap_ID(void) const
{
	return(HeapID);
}


bool SuperWeaponTypeClass::Read_INI(CCINIClass const & ini)
{
	if (BASECLASS::Read_INI(ini)) {

		Weapon = TGet_Class(ini, IniName, "WeaponType", Weapon);

		VoxRecharge = ini.Get_VoxType(IniName, "RechargeVoice", VoxRecharge);
		VoxCharging = ini.Get_VoxType(IniName, "ChargingVoice", VoxCharging);
		VoxImpatient = ini.Get_VoxType(IniName, "ImpatientVoice", VoxImpatient);
		VoxSuspend = ini.Get_VoxType(IniName, "SuspendVoice", VoxSuspend);

		Action = ini.Get_ActionType(IniName, "Action", Action);
		IsPowered = ini.Get_Bool(IniName, "IsPowered", IsPowered);

		char buffer[40];
		ini.Get_String(IniName, "Type", "", buffer, sizeof(buffer));
		if (strlen(buffer) != 0) {
			SuperWeaponType type = Special_From_Name(buffer);
			if (type != SUPER_NONE) Type = type;
		}

		AuxBuilding = TGet_Class(ini, IniName, "AuxBuilding", AuxBuilding);
		UseChargeDrain = ini.Get_Bool(IniName, "UseChargeDrain", UseChargeDrain);
		IsManualControl = ini.Get_Bool(IniName, "ManualControl", IsManualControl);
		Description = ini.Get_String(Name(), "Description", Description.c_str());

		CameoSortOrder = ini.Get_Int(IniName, "CameoSortOrder", CameoSortOrder);

		double recharge = ini.Get_Float(IniName, "RechargeTime");
		if (recharge != 0.0) {
			RechargeTime = recharge * TICKS_PER_MINUTE;
		}

		ini.Get_String(IniName, "SidebarImage", SidebarImage);

		char fullname[_MAX_FNAME+_MAX_EXT];
		_makepath(fullname, NULL, NULL, SidebarImage, ".SHP");
		CameoData = (ShapeSet *)MFCD::Retrieve(fullname);
		if (CameoData == NULL) {
			CameoData = (ShapeSet *)MFCD::Retrieve("XXICON.SHP");
		}

		return(true);
	}
	return(false);
}


SuperWeaponType SuperWeaponTypeClass::From_Name(char const * name)
{
	if (name != NULL) {
		for (int classid = SUPER_FIRST; classid < SuperWeaponTypes.Count(); classid++) {
			if (stricmp(SuperWeaponTypes[classid]->IniName, name) == 0) {
				return(SuperWeaponType)classid;
			}
		}
	}
	return(SUPER_NONE);
}


SuperWeaponTypeClass * SuperWeaponTypeClass::From_Action(ActionType action)
{
	for (int classid = SUPER_FIRST; classid < SuperWeaponTypes.Count(); classid++) {
		if (SuperWeaponTypes[classid]->Action == action) {
			return(SuperWeaponTypes[classid]);
		}
	}
	return(NULL);
}


SuperWeaponTypeClass * SuperWeaponTypeClass::Find_Or_Make(const char *name)
{
	return(TFind_Or_Make<SuperWeaponTypeClass>(name, SuperWeaponTypes));
}


/// <summary>
/// For the EM pulse, returns ACTION_EMPULSE_RANGE if no cannon can reach the cell.
/// </summary>
ActionType SuperWeaponTypeClass::What_Action(Cell const & cell, ObjectClass * object)
{
	if (Type != SUPER_EM_PULSE) {
		return(Action);
	}

	if (HeapID >= PlayerPtr->SuperWeapon.Count()) {
		return(ACTION_EMPULSE_RANGE);
	}

	SuperClass const * super = PlayerPtr->SuperWeapon[HeapID];
	if (super->Pulse_Launch_Site(cell) == NULL || !super->Is_In_Range(cell)) {
		return(ACTION_EMPULSE_RANGE);
	}
	return(ACTION_EMPULSE);
}
