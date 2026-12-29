/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "objtype.h"
#include "rgb.h"
#include "typelist.h"

#include "particle.hh"


class WarheadTypeClass;
class ParticleTypeClass;


class ParticleTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:
		ParticleTypeClass(char const * ininame = NULL);
		virtual ~ParticleTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual void Detach(AbstractClass const * target, bool all = true) override;

		virtual bool Read_INI(CCINIClass const & ini) override;
		virtual bool Create_And_Place(Cell const & , HouseClass * house = NULL) const override;
		virtual ObjectClass * Create_One_Of(HouseClass *) const override;

		static ParticleType From_Name(char const * name);
		static const char * Name_From(ParticleType particle);
		static ParticleTypeClass * Find_Or_Make(char const * name);

	public:
		Point3D NextParticleOffset;

		// Sparks get a random speed of up to this much in either direction, in leptons per frame.
		int XVelocity;
		int YVelocity;

		int MinZVelocity;
		// Up to this much is added to MinZVelocity at random.
		int ZVelocityRange;

		// Added to ColorAccum each frame.
		double ColorSpeed;

		TypeList<RGBClass> ColorList;

		// Particles start with a random color between these. If both are black, they start with the
		// first of ColorList.
		RGBClass StartColor1;
		RGBClass StartColor2;

		// Frames between two hits.
		int MaxDC;

		// Shortest lifetime in frames. The real one is up to twice as long, or up to 9 frames
		// longer for a railgun.
		int MaxEC;

		WarheadTypeClass * Warhead;

		int Damage;

		// Both are unused.
		int StartFrame;
		int NumLoopFrames;

		// 0, 25, 50 or 75.
		int Translucency;

		int WindEffect;

		// In leptons per frame.
		float Velocity;

		float Deacc;

		// In leptons. Only used by smoke, for the distance between the particles that replace a
		// finished one.
		int Radius;

		bool DeleteOnStateLimit;

		// Last frame of the animation.
		char EndStateAI;

		char StartStateAI;

		// Game frames per frame of the animation.
		char StateAIAdvance;

		// The last frame that does damage. Only used by fire.
		char FinalDamageState;

		// Fire gets more translucent at these frames.
		unsigned char Translucent25State;
		unsigned char Translucent50State;

		// Plays the animation at a speed that reaches FinalDamageState at the target.
		bool IsNormalized;

		ParticleType NextParticle;

		ParticleBehaviorType BehavesLike;
};

ParticleBehaviorType Particle_Behavior_From_Name(char const * name);
