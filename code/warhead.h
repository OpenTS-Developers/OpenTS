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

/* $Header: /CounterStrike/WARHEAD.H 1     3/03/97 10:26a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : WARHEAD.H                                                    *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 05/17/96                                                     *
 *                                                                                             *
 *                  Last Update : May 17, 1996 [JLB]                                           *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "abstype.h"
#include "armortype.h"
#include "typelist.h"

#include "armor.hh"
#include "rtti.hh"

#include <optional>

class AnimTypeClass;
class ObjectClass;
class ParticleSystemTypeClass;

/**********************************************************************
**	Each of the warhead types has specific characteristics. This structure
**	holds these characteristics.
*/
class WarheadTypeClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:
		WarheadTypeClass(char const * ininame = NULL);
		virtual ~WarheadTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual void Detach(AbstractClass const * target, bool all = true) override;

		virtual RTTIType Fetch_RTTI(void) const override;

		virtual void Compute_CRC(CRCEngine &) const override;

		bool Read_INI(CCINIClass const & ini) override;

		static WarheadTypeClass *Find_Or_Make(const char *name);
		static WarheadTypeClass *From_Name(char const * name);

		double Modifier_Against(ArmorType armor) const;

		double Kind_Modifier(RTTIType kind) const;

		double Modifier_Against(ObjectClass const & target) const;

		bool May_Fire_At(ArmorType armor) const;
		bool May_Acquire(ArmorType armor) const;
		bool May_Retaliate_Against(ArmorType armor) const;

		bool Is_Organic(void) const;

		// 0 to 1. Chance per 100 points of damage to deform the ground.
		double Deform;

		/*
		**	The warhead damage is reduced depending on the the type of armor the
		**	defender has. This table is what gives weapons their "character".
		*/
		ArmorModifiers Modifiers;

		double InfantryModifier;
		double VehicleModifier;
		double AircraftModifier;
		double BuildingModifier;
		double TerrainModifier;

		ArmorForceFire ForceFire;
		ArmorPassiveAcquire PassiveAcquire;
		ArmorRetaliate Retaliate;

		double ProneDamage;

		// Only more damage than this deforms the ground.
		int DeformThreshhold;

		/*
		**	Which explosion set to use for warhead impact.
		*/
		TypeList<AnimTypeClass const *> ExplosionSet;

		/*
		**	This specifies the infantry death animation to use if the infantry dies as
		**	a result of a warhead of this type.
		*/
		int InfantryDeath;

		/*
		**	This value control how damage from this warhead type will reduce
		**	over distance. The larger the number, the less the damage is reduced
		**	the further the distance from the source of the damage.
		*/
		int SpreadFactor;

		// Radius of the damage in cells. If this is negative, SpreadFactor is used instead.
		double CellSpread;

		// Part of the damage that is left at the edge of CellSpread, normally 0 to 1.
		double PercentAtMax;

		// Chances for each cell in the radius, 0 to 1. PercentAtMax is the part that is left at the edge.
		double ScorchChance;
		double ScorchPercentAtMax;
		double CraterChance;
		double CraterPercentAtMax;
		double CellAnimChance;
		double CellAnimPercentAtMax;

		// If this is empty, Rule->OnFire is used.
		TypeList<AnimTypeClass const *> CellAnim;

		// In frames.
		int WebDuration;

		// In frames, added or subtracted at random.
		int WebDurationVariation;

		// In cells.
		int WebRadius;

		// Percent that the victim gets slower.
		unsigned int LimpetFactor;

		ParticleSystemTypeClass *Particle;

		/*
		**	If this warhead type can destroy walls, then this flag will be true.
		*/
		bool IsWallDestroyer;

		bool IsWebby;

		/*
		**	If this warhead can destroy wooden walls, then this flag will be true.
		*/
		bool IsWoodDestroyer;

		/*
		**	Does this warhead damage tiberium?
		*/
		bool IsTiberiumDestroyer;

		std::optional<bool> Organic;

		// Sets trees on fire and lets damaged buildings burn.
		bool IsSparky;

		bool IsFire;

		// Plays a splash on water.
		bool IsConventional;

		bool IsRocker;

		bool IsBright;

		// The damage is the duration in frames, SpreadFactor the radius in cells.
		bool IsEMEffect;

		bool IsVeinhole;

		// Explosions on the ground also damage units in the air.
		bool IsVolumetric;

		// Measures the distance for the damage from the center of the cell.
		bool IsSnapToCellCenter;

		// With CellSpread, hits a building once for each of its cells in the radius. Without a value,
		// Rule->IsBuildingDamagePerCell is used.
		std::optional<bool> IsBuildingDamagePerCell;

		// -1 uses Rule->MinDamage.
		int MinDamage;
		bool IsAffectsAllies;
};
