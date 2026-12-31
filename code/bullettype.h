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

#include "targetkind.h"

#include "bullet.hh"
#include "scheme.hh"

#include <optional>


class WeaponTypeClass;
class AnimTypeClass;
class HouseClass;
class Cell;


/***************************************************************************
**	Bullets and other projectiles need some specific information according
**	to their type.
*/
class BulletTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:

		bool IsAirburst;

		bool IsFloater;

		/*
		**	Does this bullet type fly over walls?
		*/
		bool IsHigh;

		// Flies about 10 levels above the ground instead of up to 5, and dives 6 cells before the
		// target instead of 3.
		bool IsVeryHigh;

		/*
		**	Does this bullet need a shadow drawn under it?  Shadowed bullets
		**	use the Height value to offset their Y position.
		*/
		// Unused.
		bool IsShadow;

		/*
		**	If this projectile is one that ballistically arcs from ground level, up into the air and
		**	then back to the ground, where it explodes. Typical uses of this are for grenades and
		**	artillery shells.
		*/
		bool IsArcing;

		/*
		**	Certain projectiles do not travel horizontally, but rather, vertically -- they drop
		**	from a height. Bombs fall into this category and will have this value set to
		**	true. Dropping projectiles do not calculate collision with terrain (such as walls).
		*/
		bool IsDropping;

		/*
		**	Is this projectile invisible?  Some bullets and weapon effects are not directly
		**	rendered. Small caliber bullets and flame thrower flames are treated like
		**	normal projectiles for damage purposes, but are displayed using custom
		**	rules.
		*/
		bool IsInvisible;

		/*
		**	Does this bullet explode when near the target?  Some bullets only explode if
		**	it actually hits the target. Some explode even if nearby.
		*/
		// Unused.
		bool IsProximityArmed;

		/*
		**	Should fuel consumption be tracked for this projectile?  Rockets are the primary
		**	projectile with this characteristic, but even for bullets it should be checked so that
		**	bullets don't travel too far.
		*/
		bool IsFueled;

		/*
		**	Is this projectile without different facing visuals?  Most plain bullets do not change
		**	visual imagery if their facing changes. Rockets, on the other hand, are equipped with
		**	the full 32 facing imagery.
		*/
		bool IsFaceless;

		/*
		**	If this is a typically inaccurate projectile, then this flag will be true. Artillery
		**	is a prime example of this type.
		*/
		bool IsInaccurate;

		/*
		**	If this bullet can be fired on aircraft, then this flag will be true.
		*/
		bool IsAntiAircraft;

		/*
		**	If this bullet can fire upon ground targets, then this flag will be true.
		*/
		bool IsAntiGround;

		// If this has no value, IsAntiGround is used.
		std::optional<bool> IsAntiSurface;

		bool IsAntiSubmerged;

		// A torpedo. It explodes when it leaves water or beach.
		bool IsLevel;

		/*
		**	If this bullet should lose strength as it travels toward the target, then
		**	this flag will be true.
		*/
		bool IsDegenerate;

		bool IsBouncy;

		bool IsAnimPalette;

		// Splits into Cluster projectiles of the AirburstWeapon when it explodes.
		bool IsSplits;

		// The weapon only looks for vehicles.
		bool IsAntiVehicle;

		// Number of explosions, or of new projectiles if IsSplits is set.
		int Cluster;

		WeaponTypeClass *AirburstWeapon;

		double Elasticity;

		int Acceleration;

		int Color;

		AnimTypeClass *Trailer;

		/*
		**	This is the rotation speed of the bullet. It only has practical value
		**	for those projectiles that performing homing action during flight -- such
		**	as with rockets. If the ROT is zero, then no homing is performed. Otherwise
		**	the projectile is considered to be a homing type.
		*/
		int ROT;

		// 0 to 1. Chance that a new projectile keeps the target.
		float RetargetAccuracy;

		/*
		**	Some projectiles have a built in arming distance that must elapse before the
		**	projectile may explode. If this value is non-zero, then this override is
		**	applied.
		*/
		int Arming;

		unsigned char AnimLow;
		unsigned char AnimHigh;
		// In game frames per frame.
		unsigned char AnimRate;

		/*
		**	If this bullet is of the tumbling type, then this is the modulo to factor
		**	into the game frame when determining what shape number to use for the
		**	imagery.
		*/
		// Unused.
		int Tumble = 0;

		//---------------------------------------------------------------------
		BulletTypeClass(char const * name = NULL);
		virtual ~BulletTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual void Detach(AbstractClass const * target, bool all = true) override;

		virtual RTTIType Fetch_RTTI(void) const override;

		virtual void Compute_CRC(CRCEngine & crc) const override;

		static BulletTypeClass *Find_Or_Make(const char * name);

		static BulletType From_Name(char const * name);
		static const char * Name_From(BulletType bullet);

		static void Init(TheaterType ) {};
		static void One_Time(void) {BASECLASS::One_Time();}

		virtual bool Read_INI(CCINIClass const & ini) override;

		bool May_Hit(TargetKindType kind) const;

		virtual Coord const Coord_Fixup(Coord const & coord) const override;
		virtual bool Create_And_Place(Cell const & cell, HouseClass * house) const override {return(false);};
		virtual ObjectClass * Create_One_Of(HouseClass * house) const override {return(NULL);};
};
