/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "globals.h"
#include "object.h"
#include "vector.h"

#include "layer.hh"

template<class T> class DynamicVectorClass;
class ParticleSystemTypeClass;
class ObjectTypeClass;
class AbstractClass;
class ParticleClass;
class ParticleTypeClass;

class ParticleSystemClass : public ObjectClass
{
		typedef ObjectClass BASECLASS;

	public:
		ParticleSystemClass(ParticleSystemTypeClass const * system, Coord const & coord1, AbstractClass * = NULL, AbstractClass * = NULL, Coord const & coord2 = COORD_NONE);
		ParticleSystemClass(void);
		virtual ~ParticleSystemClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		// Stops creating particles. The system is deleted when the last particle is gone.
		virtual void Delete_Me(void) override { IsMarkedForDeletion = true; }

		virtual void Compute_CRC(CRCEngine & crc) const override;

		virtual RTTIType Fetch_RTTI(void) const override;

		virtual void Detach(AbstractClass const * target, bool all = true) override;;

		virtual bool Is_Inactive(void) const override;

		void Sparks_To_Use_Random_Direction(void) { IsRandomSparkDirection = true; }

		AbstractClass *Source_Object(void) const { return(Source); }
		AbstractClass *Target_Object(void) const { return(Target); }

		virtual void Draw_It(Point2D const & point, Rect const & cliprect) const override;
		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual LayerType In_Which_Layer(void) const override;
		virtual void AI(void) override;

		ParticleClass * Spawn_Held_Particle(Coord const & coord1, Coord const & coord2);
		ParticleClass * Spawn_Held_Particle_Random(Coord const & coord1, Coord const & coord2, int v);
		ParticleClass * Spawn_Particle(ParticleTypeClass *type, Coord const & coord);
		void Clear_System(void);
		bool Delete_Particle(int index);

	private:
		void Gas_AI(void);
		void Railgun_AI(void);
		void Smoke_AI(void);
		void Spark_AI(void);
		void Fire_AI(void);
		void Web_AI(void);

	public:
		ParticleSystemTypeClass * Class;
	private:
		// From the center of Source.
		Coord CoordOffset;

		DynamicVectorClass<ParticleClass *> SystemParticles;

		// Where a railgun beam ends or fire is aimed at.
		Coord SpawnCoord;

		AbstractClass * Source;

		AbstractClass * Target;
	public:
		// Game frames between two particles.
		float SpawnFrames;

		// In frames. -1 never ends.
		int Lifetime;

		// Frames left in which sparks are created.
		int SparkSpawnFrames;

		// Radius of the light, between 17 and 41.
		int SparkRadius;

		bool IsMarkedForDeletion;

		bool IsRandomSparkDirection;

};
