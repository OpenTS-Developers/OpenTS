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

#include "objtype.h"

#include "vanim.hh"

class AnimTypeClass;
class WarheadTypeClass;
class ParticleSystemTypeClass;

class VoxelAnimTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:
		/*-----------------------------------------------------------------------------------
		**	Constructor & destructors.
		*/
		VoxelAnimTypeClass(char const * ininame = NULL);
		~VoxelAnimTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		static VoxelAnimTypeClass * Find_Or_Make(char const * name);
		static VoxelAnimType From_Name(char const * name);
		static char const * Name_From(VoxelAnimType anim);

		virtual void Detach(AbstractClass const * target, bool all = true) override;

		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_VOXELANIMTYPE);}

		virtual bool Read_INI(CCINIClass const & ini) override;

		virtual bool Create_And_Place(Cell const & cell, HouseClass * house) const override {return(false);}
		virtual ObjectClass * Create_One_Of(HouseClass *) const override {return(NULL);}

	public:
		// Unused.
		bool IsNormalized;

		bool IsTranslucent;

		bool IsSharesSourceData;

		// Section of the VXL file.
		int VoxelIndex;

		// In frames.
		int Duration;

		double Elasticity;

		// In radians per frame. The INI keys are in degrees.
		double MinAngularVelocity;
		double MaxAngularVelocity;

		double MinZVel;
		double MaxZVel;

		double MaxXYVel;

		bool IsMeteor;

		VoxelAnimTypeClass const * Spawns;

		// Only used by meteors. Between 0 and twice this many are created.
		int SpawnCount;

		VocType StartSound;		// When it is created.
		VocType BounceSound;	// Each time it hits the ground.
		VocType ExpireSound;	// When its lifetime runs out.

		AnimTypeClass const * BounceAnim;

		// Without it, there is no damage at the end.
		AnimTypeClass const * ExpireAnim;

		AnimTypeClass const * TrailerAnim;

		int Damage;

		// In leptons.
		int DamageRadius;

		WarheadTypeClass const * Warhead;

		ParticleSystemTypeClass const * AttachedSystem;

		bool IsTiberium;
};

char const * VoxelAnim_Name(VoxelAnimType anim);
