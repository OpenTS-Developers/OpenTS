/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "psystype.h"

#include "ccini.h"
#include "findmake.h"
#include "globals.h"
#include "incdec.h"
#include "ptype.h"
#include "savestream.h"
#include "sun.h"
#include "tracker.h"
#include "warhead.h"


ParticleSystemTypeClass::ParticleSystemTypeClass(char const * ininame) :
	BASECLASS(ininame),
	HoldsWhat(PARTICLE_NONE),
	BehavesLike(PSYS_BEHAVIOR_NONE),
	Lifetime(-1),
	SpawnDirection(0, 0, 0),
	Spawns(false),
	SpawnFrames(1),
	Slowdown(0.0),
	ParticleCap(50),
	SpawnRadius(0),
	SpawnCutoff(0.0),
	SpawnTranslucencyCutoff(0.0),
	ParticlesPerCoord(.1),
	SpiralDeltaPerCoord(.025),
	SpiralRadius(25.0),
	PositionPerturbationCoefficient(0.0),
	MovementPerturbationCoefficient(0.0),
	VelocityPerturbationCoefficient(0.0),
	SpawnSparkPercentage(0.0),
	SparkSpawnFrames(0),
	LightSize(0),
	LaserColor(),
	IsLaser(false),
	OneFrameLight(false)
{
	Create_ID();
	ParticleSystemTypes.Add(this);
	IsSentient = true;
}


ParticleSystemTypeClass::~ParticleSystemTypeClass(void)
{
	Detach_This_From_All(this);
	ParticleSystemTypes.Delete(this);
}


bool ParticleSystemTypeClass::Read_INI(CCINIClass const & ini)
{
	char buffer[64];

	if (BASECLASS::Read_INI(ini)) {

		ini.Get_String(IniName, "HoldsWhat", "", buffer, sizeof(buffer));
		HoldsWhat = ParticleTypeClass::From_Name(buffer);

		Spawns = ini.Get_Bool(IniName, "Spawns", Spawns);
		SpawnFrames = ini.Get_Int(IniName, "SpawnFrames", SpawnFrames);
		ParticleCap = ini.Get_Int(IniName, "ParticleCap", ParticleCap);
		SpawnRadius = ini.Get_Int(IniName, "SpawnRadius", SpawnRadius);
		Slowdown = ini.Get_Float(IniName, "Slowdown", Slowdown);
		SpawnCutoff = ini.Get_Float(IniName, "SpawnCutoff", SpawnCutoff);
		SpawnTranslucencyCutoff = ini.Get_Float(IniName, "SpawnTranslucencyCutoff", SpawnTranslucencyCutoff);
		Lifetime = ini.Get_Int(IniName, "Lifetime", Lifetime);

		ini.Get_String(IniName, "BehavesLike", "", buffer, sizeof(buffer));
		BehavesLike = Particle_System_Behavior_From_Name(buffer);

		SpawnDirection = ini.Get_Vector(IniName, "SpawnDirection", SpawnDirection);
		ParticlesPerCoord = ini.Get_Float(IniName, "ParticlesPerCoord", ParticlesPerCoord);
		SpiralDeltaPerCoord = ini.Get_Float(IniName, "SpiralDeltaPerCoord", SpiralDeltaPerCoord);
		SpiralRadius = ini.Get_Float(IniName, "SpiralRadius", SpiralRadius);
		PositionPerturbationCoefficient = ini.Get_Float(IniName, "PositionPerturbationCoefficient", PositionPerturbationCoefficient);
		MovementPerturbationCoefficient = ini.Get_Float(IniName, "MovementPerturbationCoefficient", MovementPerturbationCoefficient);
		VelocityPerturbationCoefficient = ini.Get_Float(IniName, "VelocityPerturbationCoefficient", VelocityPerturbationCoefficient);
		IsLaser = ini.Get_Bool(IniName, "Laser", IsLaser);
		LaserColor = ini.Get_RGBClass(IniName, "LaserColor", LaserColor);
		SparkSpawnFrames = ini.Get_Int(IniName, "SparkSpawnFrames", SparkSpawnFrames);
		LightSize = ini.Get_Int(IniName, "LightSize", LightSize);
		OneFrameLight = ini.Get_Bool(IniName, "OneFrameLight", OneFrameLight);
		SpawnSparkPercentage = ini.Get_Float(IniName, "SpawnSparkPercentage", SpawnSparkPercentage);

		return(true);
	}
	return(false);
}


ParticleSystemType ParticleSystemTypeClass::From_Name(char const * name)
{
	if (name != NULL && stricmp(name, "<none>") && strlen(name)) {
		for (int index = PARTSYS_FIRST; index < ParticleSystemTypes.Count(); index++) {
			if (stricmp(name, ParticleSystemTypes[index]->Name()) == 0) {
				return(ParticleSystemType(index));
			}
		}
		ParticleSystemTypeClass *ptr = new ParticleSystemTypeClass(name);
		return(ParticleSystemType(ParticleSystemTypes.ID(ptr)));

	}
	return(PARTSYS_NONE);
}


const char * ParticleSystemTypeClass::Name_From(ParticleSystemType partsys)
{
	if ((unsigned)partsys < (unsigned)ParticleSystemTypes.Count()) {
		return(ParticleSystemTypes[partsys]->Name());
	}
	return("<none>");
}


void ParticleSystemTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);

	crc(HoldsWhat);
	crc(Spawns);
	crc(SpawnFrames);
	crc(Slowdown);
	crc(ParticleCap);
	crc(SpawnRadius);
	crc(SpawnCutoff);
	crc(SpawnTranslucencyCutoff);
	crc(BehavesLike);
	crc(Lifetime);

	crc(SpawnDirection.X);
	crc(SpawnDirection.Y);
	crc(SpawnDirection.Z);
	crc(ParticlesPerCoord);
	crc(SpiralDeltaPerCoord);
	crc(SpiralRadius);
	crc(PositionPerturbationCoefficient);
	crc(MovementPerturbationCoefficient);
	crc(VelocityPerturbationCoefficient);
	crc(SpawnSparkPercentage);
	crc(SparkSpawnFrames);
}


ClassID ParticleSystemTypeClass::Class_ID(void) const
{
	return(ClassID_ParticleSystemTypeClass);
}


void ParticleSystemTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(HoldsWhat);
	stream.Serialize(Spawns);
	stream.Serialize(SpawnFrames);
	stream.Serialize(Slowdown);
	stream.Serialize(ParticleCap);
	stream.Serialize(SpawnRadius);
	stream.Serialize(SpawnCutoff);
	stream.Serialize(SpawnTranslucencyCutoff);
	stream.Serialize(BehavesLike);
	stream.Serialize(Lifetime);
	stream.Serialize(SpawnDirection);
	stream.Serialize(ParticlesPerCoord);
	stream.Serialize(SpiralDeltaPerCoord);
	stream.Serialize(SpiralRadius);
	stream.Serialize(PositionPerturbationCoefficient);
	stream.Serialize(MovementPerturbationCoefficient);
	stream.Serialize(VelocityPerturbationCoefficient);
	stream.Serialize(SpawnSparkPercentage);
	stream.Serialize(SparkSpawnFrames);
	stream.Serialize(LightSize);
	stream.Serialize(LaserColor);
	stream.Serialize(IsLaser);
	stream.Serialize(OneFrameLight);
}


ParticleSystemBehaviorType Particle_System_Behavior_From_Name(char const * name)
{
	static char const * _BehaviorNames[PSYS_BEHAVIOR_COUNT] = {
		"Smoke",
		"Gas",
		"Fire",
		"Spark",
		"Railgun",
		"Web",
		"WeakGas"
	};

	for (ParticleSystemBehaviorType behavior = PSYS_BEHAVIOR_FIRST; behavior < PSYS_BEHAVIOR_COUNT; behavior++) {
		if (!strcmpi(name, _BehaviorNames[behavior])) {
			return(behavior);
		}
	}
	return(PSYS_BEHAVIOR_NONE);
}


ParticleSystemTypeClass * ParticleSystemTypeClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<ParticleSystemTypeClass>(name, ParticleSystemTypes));
}


RTTIType ParticleSystemTypeClass::Fetch_RTTI(void) const
{
	return(RTTI_PARTICLESYSTEMTYPE);
}


bool ParticleSystemTypeClass::Create_And_Place(Cell const & , HouseClass * house) const
{
	return(false);
}


ObjectClass * ParticleSystemTypeClass::Create_One_Of(HouseClass *) const
{
	return(NULL);
}
