/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "vanimtype.h"

#include "animtype.h"
#include "ccfile.h"
#include "ccini.h"
#include "findmake.h"
#include "globals.h"
#include "psystype.h"
#include "savestream.h"
#include "stimer.h"
#include "sun.h"
#include "swizzle.h"
#include "techtype.h"
#include "tracker.h"
#include "vector.h"
#include "warhead.h"


VoxelAnimTypeClass::VoxelAnimTypeClass(char const * ininame) :
	BASECLASS(ininame),
	IsNormalized(false),
	IsTranslucent(false),
	IsSharesSourceData(false),
	VoxelIndex(0),
	Duration(2 * TICKS_PER_SECOND),
	Elasticity(0.8f),
	MinAngularVelocity(0),
	MaxAngularVelocity(10.0 * (3.1415 / 180.0)),
	MinZVel(3.5),
	MaxZVel(5),
	MaxXYVel(15),
	IsMeteor(false),
	Spawns(NULL),
	SpawnCount(0),
	StartSound(VOC_NONE),
	BounceSound(VOC_NONE),
	ExpireSound(VOC_NONE),
	BounceAnim(NULL),
	ExpireAnim(NULL),
	TrailerAnim(NULL),
	Damage(0),
	DamageRadius(0),
	Warhead(NULL),
	AttachedSystem(NULL),
	IsTiberium(false)
{
	Create_ID();
	IsLegalTarget = false;
	IsSentient = true;
	IsStealthy = true;
	IsSelectable = true;
	IsInsignificant = true;
	IsImmune = true;
	IsFootprint = false;
	AbstractTypePtrTracker.Add(this);
	VoxelAnimTypes.Add(this);
}


VoxelAnimTypeClass::~VoxelAnimTypeClass(void)
{
	Detach_This_From_All(this);
	AbstractTypePtrTracker.Delete(this);
	VoxelAnimTypes.Delete(this);
	// The model belongs to ShareSource, so don't delete it.
	if (IsSharesSourceData) {
		Voxel.VoxLib = NULL;
		Voxel.MotLib = NULL;
	}
}


bool VoxelAnimTypeClass::Read_INI(CCINIClass const & ini)
{
	if (BASECLASS::Read_INI(ini)) {

		IsNormalized = ini.Get_Bool(IniName, "Normalized", IsNormalized);
		IsTranslucent = ini.Get_Bool(IniName, "Translucent", IsTranslucent);
		IsTiberium = ini.Get_Bool(IniName, "IsTiberium", IsTiberium);
		IsMeteor = ini.Get_Bool(IniName, "IsMeteor", IsMeteor);
		Elasticity = ini.Get_Float(IniName, "Elasticity", Elasticity);

		double min_angular_vel = ini.Get_Float(IniName, "MinAngularVelocity", -1.0);
		if (min_angular_vel != 0.0) {
			MinAngularVelocity = min_angular_vel * (3.1415 / 180.0);
		}

		double max_angular_vel = ini.Get_Float(IniName, "MaxAngularVelocity", -1.0);
		if (max_angular_vel != 0.0) {
			MaxAngularVelocity = max_angular_vel * (3.1415 / 180.0);
		}

		Duration = ini.Get_Int(IniName, "Duration", Duration);
		MinZVel = ini.Get_Float(IniName, "MinZVel", MinZVel);
		MaxZVel = ini.Get_Float(IniName, "MaxZVel", MaxZVel);
		MaxXYVel = ini.Get_Float(IniName, "MaxXYVel", MaxXYVel);

		Spawns = TGet_Class(ini, IniName, "Spawns", Spawns);
		SpawnCount = ini.Get_Int(IniName, "SpawnCount", SpawnCount);

		bool share_body_data = ini.Get_Bool(IniName, "ShareBodyData", false);
		bool share_turret_data = ini.Get_Bool(IniName, "ShareTurretData", false);
		bool share_barrel_data = ini.Get_Bool(IniName, "ShareBarrelData", false);

		TargetClass share_source;

		VoxelIndex = ini.Get_Int(IniName, "VoxelIndex", VoxelIndex);

		StartSound = ini.Get_VocType(IniName, "StartSound", StartSound);
		BounceSound = ini.Get_VocType(IniName, "BounceSound", BounceSound);
		ExpireSound = ini.Get_VocType(IniName, "ExpireSound", ExpireSound);

		BounceAnim = TGet_Class(ini, IniName, "BounceAnim", BounceAnim);
		ExpireAnim = TGet_Class(ini, IniName, "ExpireAnim", ExpireAnim);
		TrailerAnim = TGet_Class(ini, IniName, "TrailerAnim", TrailerAnim);

		Damage = ini.Get_Int(IniName, "Damage", Damage);
		DamageRadius = ini.Get_Int(IniName, "DamageRadius", DamageRadius);

		Warhead = TGet_Class(ini, IniName, "Warhead", Warhead);
		AttachedSystem = TGet_Class(ini, IniName, "AttachedSystem", AttachedSystem);

		IsSharesSourceData = share_body_data || share_barrel_data || share_turret_data;

		if (IsSharesSourceData) {
			share_source = ini.Get_Target(IniName, "ShareSource", TargetClass());
			TechnoTypeClass const * source = share_source.As_TechnoType();
			if (source) {
				if (share_body_data) {
					Voxel = source->Voxel;
				} else if (share_turret_data) {
					Voxel = source->AuxVoxel;
				} else if (share_barrel_data) {
					Voxel = source->AuxVoxel2;
				}
			} else {
				Voxel.VoxLib = NULL;
				Voxel.MotLib = NULL;
			}
		} else {
			char path[512];
			_makepath(path, NULL, NULL, GraphicName, ".VXL");
			CCFileClass file(path);
			if (Voxel.VoxLib) {
				delete Voxel.VoxLib;
			}
			Voxel.VoxLib = new VoxelLibrary(file, false);
		}
		return(true);
	}
	return(false);
}


char const * VoxelAnimTypeClass::Name_From(VoxelAnimType anim)
{
	if ((unsigned)anim > (unsigned)VoxelAnimTypes.Count()) return("");

	return(VoxelAnimTypes[anim]->IniName);
}


VoxelAnimType VoxelAnimTypeClass::From_Name(char const * name)
{
	if (name != NULL) {
		for (int index = VANIM_FIRST; index < VoxelAnimTypes.Count(); index++) {
			if (stricmp(VoxelAnimTypes[index]->IniName, name) == 0) {
				return(VoxelAnimType(index));
			}
		}
	}
	return(VANIM_NONE);
}


void VoxelAnimTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(IsNormalized);
	crc(IsTranslucent);
	crc(IsSharesSourceData);
	crc(VoxelIndex);
	crc(Duration);
	crc(Elasticity);
	crc(MinAngularVelocity);
	crc(MaxAngularVelocity);
	crc(MinZVel);
	crc(MaxZVel);
	crc(MaxXYVel);
	crc(IsMeteor);
	if (Spawns != NULL) crc(Spawns->Fetch_ID());
	crc(SpawnCount);
	if (BounceAnim != NULL) crc(BounceAnim->Fetch_ID());
	if (ExpireAnim != NULL) crc(ExpireAnim->Fetch_ID());
	if (TrailerAnim != NULL) crc(TrailerAnim->Fetch_ID());
	crc(Damage);
	crc(DamageRadius);
	if (Warhead != NULL) crc(Warhead->Fetch_ID());
	if (AttachedSystem != NULL) crc(AttachedSystem->Fetch_ID());
	crc(IsTiberium);
}


ClassID VoxelAnimTypeClass::Class_ID(void) const
{
	return(ClassID_VoxelAnimTypeClass);
}


void VoxelAnimTypeClass::Post_Load(void)
{
	BASECLASS::Post_Load();

	Fetch_Voxel_Image();
}


void VoxelAnimTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(IsNormalized);
	stream.Serialize(IsTranslucent);
	stream.Serialize(IsSharesSourceData);
	stream.Serialize(VoxelIndex);
	stream.Serialize(Duration);
	stream.Serialize(Elasticity);
	stream.Serialize(MinAngularVelocity);
	stream.Serialize(MaxAngularVelocity);
	stream.Serialize(MinZVel);
	stream.Serialize(MaxZVel);
	stream.Serialize(MaxXYVel);
	stream.Serialize(IsMeteor);
	stream.Serialize(Spawns);
	stream.Serialize(SpawnCount);
	stream.Serialize(StartSound);
	stream.Serialize(BounceSound);
	stream.Serialize(ExpireSound);
	stream.Serialize(BounceAnim);
	stream.Serialize(ExpireAnim);
	stream.Serialize(TrailerAnim);
	stream.Serialize(Damage);
	stream.Serialize(DamageRadius);
	stream.Serialize(Warhead);
	stream.Serialize(AttachedSystem);
	stream.Serialize(IsTiberium);
}


void VoxelAnimTypeClass::Detach(AbstractClass const * target, bool all)
{
	if (Warhead == target) {
		Warhead = NULL;
	}
	if (BounceAnim == target) {
		BounceAnim = NULL;
	}
	if (ExpireAnim == target) {
		ExpireAnim = NULL;
	}
	if (TrailerAnim == target) {
		TrailerAnim = NULL;
	}
	if (Spawns == target) {
		Spawns = NULL;
	}
	if (AttachedSystem == target) {
		AttachedSystem = NULL;
	}
}


VoxelAnimTypeClass * VoxelAnimTypeClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<VoxelAnimTypeClass>(name, VoxelAnimTypes));
}
