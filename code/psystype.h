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
#include "partsys.hh"


class ParticleSystemTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:
		ParticleSystemTypeClass(char const * ininame = NULL);
		virtual ~ParticleSystemTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;

		virtual bool Read_INI(CCINIClass const & ini) override;
		virtual bool Create_And_Place(Cell const & , HouseClass * house = NULL) const override;
		virtual ObjectClass * Create_One_Of(HouseClass *) const override;

		static ParticleSystemType From_Name(char const * name);
		static char const * Name_From(ParticleSystemType partsys);
		static ParticleSystemTypeClass * Find_Or_Make(char const * name);

		ParticleSystemBehaviorType Behaves_Like(void) const { return(BehavesLike); }

	public:
		ParticleType HoldsWhat;

		// Unused.
		bool Spawns;

		// Game frames between two particles.
		int SpawnFrames;

		// Added to SpawnFrames each frame. Only used by smoke.
		float Slowdown;

		// Each burst of sparks has between half of this and this many particles.
		int ParticleCap;

		// In leptons. Only used by smoke.
		int SpawnRadius;

		// Smoke ends when SpawnFrames is above this.
		float SpawnCutoff;

		// New smoke particles are more translucent when SpawnFrames is above this.
		float SpawnTranslucencyCutoff;

		ParticleSystemBehaviorType BehavesLike;

		// In frames. -1 never ends.
		int Lifetime;

		TPoint3D<float> SpawnDirection;

		// Particles per lepton of the beam.
		double ParticlesPerCoord;

		// In radians per lepton.
		double SpiralDeltaPerCoord;

		// In leptons.
		double SpiralRadius;

		double PositionPerturbationCoefficient;

		double MovementPerturbationCoefficient;

		double VelocityPerturbationCoefficient;

		// 0 to 1. Chance to create sparks, for each frame.
		double SpawnSparkPercentage;

		// Frames in which sparks are created.
		int SparkSpawnFrames;

		// 0 for no light.
		int LightSize;

		RGBClass LaserColor;

		bool IsLaser;

		// Draw the light while there are particles, brighter with more of them.
		bool OneFrameLight;
};

ParticleSystemBehaviorType Particle_System_Behavior_From_Name(char const * name);
