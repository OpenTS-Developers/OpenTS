/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "ptype.h"

#include "ccini.h"
#include "findmake.h"
#include "globals.h"
#include "incdec.h"
#include "savestream.h"
#include "sun.h"
#include "swizzle.h"
#include "tracker.h"
#include "warhead.h"


ParticleTypeClass::ParticleTypeClass(char const * ininame) :
	BASECLASS(ininame),
	NextParticleOffset(0, 0, 0),
	ColorSpeed(0),
	XVelocity(1),
	YVelocity(1),
	MinZVelocity(0),
	ZVelocityRange(1),
	ColorList(),
	StartColor1(),
	StartColor2(),
	Translucent25State(-1),
	Translucent50State(-1),
	MaxDC(0),
	MaxEC(1),
	Warhead(NULL),
	Damage(0),
	StartFrame(0),
	NumLoopFrames(1),
	Translucency(0),
	WindEffect(0),
	Velocity(0),
	Deacc(0),
	Radius(0),
	DeleteOnStateLimit(false),
	EndStateAI(0),
	StartStateAI(0),
	StateAIAdvance(4),
	FinalDamageState(0),
	IsNormalized(false),
	NextParticle(PARTICLE_NONE),
	BehavesLike(BEHAVIOR_NONE)
{
	ParticleTypes.Add(this);
	AbstractTypePtrTracker.Add(this);
	IsSentient = false;
}


ParticleTypeClass::~ParticleTypeClass(void)
{
	Detach_This_From_All(this);
	AbstractTypePtrTracker.Delete(this);
	ParticleTypes.Delete(this);
}


bool ParticleTypeClass::Read_INI(CCINIClass const & ini)
{
	if (BASECLASS::Read_INI(ini)) {
		ColorList = ini.Get_RGBClass_List(IniName, "ColorList", {});

		MaxDC = ini.Get_Int(IniName, "MaxDC", MaxDC);
		MaxEC = ini.Get_Int(IniName, "MaxEC", MaxEC);

		Damage = ini.Get_Int(IniName, "Damage", Damage);
		Warhead = TGet_Class(ini, IniName, "Warhead", Warhead);

		StartFrame = ini.Get_Int(IniName, "StartFrame", StartFrame);
		NumLoopFrames = ini.Get_Int(IniName, "NumLoopFrames", NumLoopFrames);

		Translucency = ini.Get_Int(IniName, "Translucency", Translucency);
		WindEffect = ini.Get_Int(IniName, "WindEffect", WindEffect);

		Velocity = ini.Get_Float(IniName, "Velocity", Velocity);
		Deacc = ini.Get_Float(IniName, "Deacc", Deacc);

		Radius = ini.Get_Int(IniName, "Radius", Radius);
		DeleteOnStateLimit = ini.Get_Bool(IniName, "DeleteOnStateLimit", DeleteOnStateLimit);

		EndStateAI = ini.Get_Int(IniName, "EndStateAI", EndStateAI);
		StartStateAI = ini.Get_Int(IniName, "StartStateAI", StartStateAI);
		StateAIAdvance = ini.Get_Int(IniName, "StateAIAdvance", StateAIAdvance);

		Translucent50State = ini.Get_Int(IniName, "Translucent50State", Translucent50State);
		Translucent25State = ini.Get_Int(IniName, "Translucent25State", Translucent25State);

		IsNormalized = ini.Get_Bool(IniName, "Normalized", IsNormalized);
		ColorSpeed = ini.Get_Float(IniName, "ColorSpeed", ColorSpeed);

		XVelocity = ini.Get_Int(IniName, "XVelocity", XVelocity);
		YVelocity = ini.Get_Int(IniName, "YVelocity", YVelocity);
		MinZVelocity = ini.Get_Int(IniName, "MinZVelocity", MinZVelocity);
		ZVelocityRange = ini.Get_Int(IniName, "ZVelocityRange", ZVelocityRange);

		NextParticleOffset = ini.Get_Offset(IniName, "NextParticleOffset", NextParticleOffset);

		StartColor1 = ini.Get_RGBClass(IniName, "StartColor1", StartColor1);
		StartColor2 = ini.Get_RGBClass(IniName, "StartColor2", StartColor2);

		FinalDamageState = ini.Get_Int(IniName, "FinalDamageState", EndStateAI);

		char buffer[32];
		if (ini.Get_String(IniName, "NextParticle", NULL, buffer, sizeof(buffer))) {
			NextParticle = ParticleTypeClass::From_Name(buffer);
		}

		buffer[0] = '\0';
		ini.Get_String(IniName, "BehavesLike", NULL, buffer, sizeof(buffer));
		BehavesLike = Particle_Behavior_From_Name(buffer);

		return(true);
	}
	return(false);
}


ParticleType ParticleTypeClass::From_Name(char const * name)
{
	if (name != NULL && stricmp(name, "<none>")) {
		for (int index = PARTICLE_FIRST; index < ParticleTypes.Count(); index++) {
			if (stricmp(name, ParticleTypes[index]->Name()) == 0) {
				return(ParticleType(index));
			}
		}
		ParticleTypeClass *ptr = new ParticleTypeClass(name);
		return(ParticleType(ParticleTypes.ID(ptr)));

	}
	return(PARTICLE_NONE);
}


const char * ParticleTypeClass::Name_From(ParticleType particle)
{
	if ((unsigned)particle < (unsigned)ParticleTypes.Count()) {
		return(ParticleTypes[particle]->Name());
	}
	return(NULL);
}


void ParticleTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);

	crc(NextParticleOffset.X);
	crc(NextParticleOffset.Y);
	crc(NextParticleOffset.Z);
	crc(XVelocity);
	crc(YVelocity);
	crc(MinZVelocity);
	crc(ZVelocityRange);
	crc(ColorSpeed);
	crc(ColorList.Count());
	crc(StartColor1.Get_Red());
	crc(StartColor1.Get_Green());
	crc(StartColor1.Get_Blue());
	crc(StartColor2.Get_Red());
	crc(StartColor2.Get_Green());
	crc(StartColor2.Get_Blue());
	crc(MaxDC);
	crc(MaxEC);
	if (Warhead != NULL) crc(Warhead->Fetch_ID());
	crc(Damage);
	crc(StartFrame);
	crc(NumLoopFrames);
	crc(Translucency);
	crc(WindEffect);
	crc(Velocity);
	crc(Deacc);
	crc(Radius);
	crc(DeleteOnStateLimit);
	crc(EndStateAI);
	crc(StartStateAI);
	crc(StateAIAdvance);
	crc(FinalDamageState);
	crc(Translucent25State);
	crc(Translucent50State);
	crc(IsNormalized);
	crc(NextParticle);
	crc(BehavesLike);
}


ClassID ParticleTypeClass::Class_ID(void) const
{
	return(ClassID_ParticleTypeClass);
}


void ParticleTypeClass::Post_Load(void)
{
	BASECLASS::Post_Load();

	Fetch_Normal_Image();
}


void ParticleTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(NextParticleOffset);
	stream.Serialize(XVelocity);
	stream.Serialize(YVelocity);
	stream.Serialize(MinZVelocity);
	stream.Serialize(ZVelocityRange);
	stream.Serialize(ColorSpeed);
	stream.Serialize(ColorList);
	stream.Serialize(StartColor1);
	stream.Serialize(StartColor2);
	stream.Serialize(MaxDC);
	stream.Serialize(MaxEC);
	stream.Serialize(Warhead);
	stream.Serialize(Damage);
	stream.Serialize(StartFrame);
	stream.Serialize(NumLoopFrames);
	stream.Serialize(Translucency);
	stream.Serialize(WindEffect);
	stream.Serialize(Velocity);
	stream.Serialize(Deacc);
	stream.Serialize(Radius);
	stream.Serialize(DeleteOnStateLimit);
	stream.Serialize(EndStateAI);
	stream.Serialize(StartStateAI);
	stream.Serialize(StateAIAdvance);
	stream.Serialize(FinalDamageState);
	stream.Serialize(Translucent25State);
	stream.Serialize(Translucent50State);
	stream.Serialize(IsNormalized);
	stream.Serialize(NextParticle);
	stream.Serialize(BehavesLike);
}


ParticleTypeClass * ParticleTypeClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<ParticleTypeClass>(name, ParticleTypes));
}


void ParticleTypeClass::Detach(AbstractClass const * target, bool all)
{
	BASECLASS::Detach(target, all);

	if (Warhead == target) {
		Warhead = NULL;
	}
}


ParticleBehaviorType Particle_Behavior_From_Name(char const * name)
{
	static char const * _BehaviorNames[BEHAVIOR_COUNT] = {
		"Gas",
		"Smoke",
		"Fire",
		"Spark",
		"Railgun",
		"Web",
		"WeakGas"
	};

	for (ParticleBehaviorType behavior = BEHAVIOR_FIRST; behavior < BEHAVIOR_COUNT; behavior++) {
		if (!strcmpi(name, _BehaviorNames[behavior])) {
			return(behavior);
		}
	}
	return(BEHAVIOR_NONE);
}


RTTIType ParticleTypeClass::Fetch_RTTI(void) const
{
	return(RTTI_PARTICLETYPE);
}


bool ParticleTypeClass::Create_And_Place(Cell const & , HouseClass * house) const
{
	return(false);
}


ObjectClass * ParticleTypeClass::Create_One_Of(HouseClass *) const
{
	return(NULL);
}
