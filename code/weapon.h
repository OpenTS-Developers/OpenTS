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

/* $Header: /CounterStrike/WEAPON.H 1     3/03/97 10:26a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : WEAPON.H                                                     *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 05/17/96                                                     *
 *                                                                                             *
 *                  Last Update : May 17, 1996 [JLB]                                           *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "abstype.h"
#include "rgb.h"
#include "targetkind.h"
#include "typelist.h"

#include "mph.hh"
#include "threat.hh"
#include "weapon.hh"

class ParticleSystemTypeClass;
class AnimTypeClass;
class WarheadTypeClass;
class BulletTypeClass;


/**********************************************************************
**	This is the constant data associated with a weapon. Some objects
**	can have multiple weapons and this class is used to isolate and
**	specify this data in a convenient and selfcontained way.
*/
class WeaponTypeClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:
		WeaponTypeClass(char const * ininame = NULL);
		~WeaponTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		static WeaponType From_Name(char const * name);

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_WEAPONTYPE);}

		virtual void Compute_CRC(CRCEngine &) const override;

		static WeaponTypeClass *Find_Or_Make(const char * name);

		char const * Name(void) const {return(IniName);}
		bool Read_INI(CCINIClass const & ini) override;
		ThreatType Allowed_Threats(void) const;
		bool Is_Wall_Destroyer(void) const;
		bool May_Hit(TargetKindType kind) const;
		bool May_Fire_At(AbstractClass const * target) const;

		void Init_Max_Speed(void);

		// Damage of railguns and sonic waves to everything in their path.
		int AmbientDamage;

		/*
		**	This is the number of shots this weapon first (in rapid succession).
		**	The normal value is 1, but for the case of two shooter weapons such as
		**	the double barreled gun turrets of the Mammoth tank, this value will be
		**	set to 2.
		*/
		int Burst;

		/*
		**	This is the unit class of the projectile fired. A subset of the unit types
		**	represent projectiles. It is one of these classes that is specified here.
		**	If this object does not fire anything, then this value will be BULLET_NONE.
		*/
		BulletTypeClass const * Bullet;

		/*
		**	This is the damage (explosive load) to be assigned to the projectile that
		**	this object fires. For the rare healing weapon, this value is negative.
		*/
		int Attack;

		/*
		**	Speed of the projectile launched.
		*/
		MPHType MaxSpeed;

		/*
		**	Warhead to attach to the projectile.
		*/
		WarheadTypeClass const * WarheadPtr;

		/*
		**	Objects that fire (which can be buildings as well) will fire at a
		**	frequency controlled by this value. This value serves as a count
		**	down timer between shots. The smaller the value, the faster the
		**	rate of fire.
		*/
		int ROF;

		/*
		**	When this object fires, the range at which it's projectiles travel is
		**	controlled by this value. The value represents the number of cells the
		**	projectile will travel. Objects outside of this range will not be fired
		**	upon (in normal circumstances).
		*/
		LEPTON Range;

		// Projectiles with IsFueled explode after this distance.
		LEPTON ProjectileRange;

		// Frames after the first to fourth shot of a burst. -1 is a random delay of 3 to 5 frames.
		int BurstDelay[4];

		LEPTON MinimumRange;

		/*
		**	This is the typical sound generated when firing.
		*/
		TypeList<int> Sound;

		/*
		**	This is the animation to display at the firing coordinate.
		*/
		TypeList<AnimTypeClass const *> Anim;

		ParticleSystemTypeClass *AttachedParticleSystem;

		RGBClass LaserInnerColor;

		RGBClass LaserOuterColor;

		// The outer color varies at random by up to this much.
		RGBClass LaserOuterSpread;

		bool UseFireParticles;

		bool UseSparkParticles;

		bool IsRailgun;

		// Uses the high arc.
		bool IsLobber;

		bool IsBright;

		// In frames.
		char LaserDuration;

		bool IsBigLaser;

		bool IsSonic;

		/*
		**	Increase the weapon speed if the target is flying.
		*/
		// Unused.
		bool IsTurboBoosted;

		/*
		**	If potential targets of this weapon should be scanned for
		**	nearby friendly structures and if found, firing upon the target
		**	would be discouraged, then this flag will be true.
		*/
		bool IsSupressed;

		/*
		**	If this weapon is equipped with a camera that reveals the
		**	area around the firer, then this flag will be true.
		*/
		bool IsCamera;

		/*
		**	If this weapon requires charging before it can fire, then this
		**	flag is true. In actuality, this only applies to the Tesla coil
		**	which has specific charging animation. The normal rate of fire
		**	value suffices for all other cases.
		*/
		bool IsElectric;

		bool IsLaser;

		// Can't fire in an ion storm.
		bool IsIonSensitive;

		// Firing destroys the unit.
		bool IsSuicide;

		// The unit disappears without an explosion.
		bool IsDeleteOnSuicide;

		bool IsNeverUse;

		bool IsDecloakToFire;
};
