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

#include "face.h"
#include "techtype.h"

#include "land.hh"
#include "unit.hh"

class ConvertClass;
class Surface;

/***************************************************************************
**	The various unit types need specific data that is unique to units as
**	opposed to buildings. This derived class elaborates these additional
**	data types.
*/
class UnitTypeClass : public TechnoTypeClass
{
		typedef TechnoTypeClass BASECLASS;

		enum {
			FIRING_SYNC_FRAME_MAX = 2,
		};

	public:
		/*
		**	This value represents the unit class. It can serve as a unique
		**	identification number for this unit class.
		*/
		UnitType HeapID;

		LandType MovementRestrictedTo;

		// Unused.
		TPoint3D<int> HalfDamageSmokeLocation;

		// The unit doesn't accelerate or brake, even if IsAccelerates is set.
		bool IsPassive;

		/*
		**	If this unit can appear out of a crate, then this flag will be true.
		*/
		bool IsCrateGoodie;

		/*
		**	Does this unit go into harvesting mode when it stops on a tiberium
		**	field?  Typically, only one unit does this and that is the harvester.
		*/
		bool IsToHarvest;

		bool IsToVeinHarvest;

		bool IsNaval;

		// Empty if the INI file doesn't set it. Use Sinks_When_Destroyed.
		std::optional<bool> Sinks;

		bool IsIcebreaker;

		VocType SinkingSound;
		VocType VoiceSinking;

		/*
		**	If this unit has a firing animation, this flag is true. Infantry and some special
		**	vehicles are the ones with firing animations.
		*/
		bool IsFireAnim;

		/*
		**	Many vehicles have a turret with restricted motion. These vehicles must move the
		**	turret into a locked down position while travelling. Rocket launchers and artillery
		**	are good examples of this kind of unit.
		*/
		// Set for every unit without a turret.
		bool IsLockTurret;

		/*
		**	If this unit cannot fire while moving, then this flag will be
		**	true. Such a unit must stop and stabilize for a bit before it
		**	can fire.
		*/
		bool IsNoFireWhileMoving;

		bool IsDeployToFire;

		bool IsTilter;

		bool IsUseTurretShadow;

		bool IsTooBigToFitUnderBridge;

		bool IsTotable;

		bool IsSmallVisceroid;

		bool IsLargeVisceroid;

		bool IsCarriesCrate;

		// NULL if there is no AltImageFile. Visceroids use it for some of their frames.
		const void * AltImageData;

		bool IsNonVehicle;

		bool IsJellyfish;

		bool IsLimpetDrone;

		bool IsMobileEMP;

		bool IsCoreDefender;

		// Per facing. If this is 0, the first walk frame is used.
		char StandingFrames;

		// If this is 0, the unit explodes at once.
		char DeathFrames;

		// Game frames per image, at least 1.
		char DeathFrameRate;

		// For the mobile EMP, in frames of charging.
		unsigned MaxCharge;

		int StartCharge;

		// The FiringSyncDelay at which the first two shots of a burst are fired, or -1 for no
		// delay. It counts down.
		int FiringSyncFrame[FIRING_SYNC_FRAME_MAX];

		int StartStandFrame;

		int StartWalkFrame;

		int StartFiringFrame;

		// -1 if there is no death animation.
		int StartDeathFrame;

		// Game frames until the dead unit explodes.
		int MaxDeathCounter;

		int Facings;

		int TurretFacings;

		// -1 if the turret frames come right after the walk frames.
		int StartTurretFrame;

		// Per facing.
		char WalkFrames;

		// Per facing. 0 if there is no firing animation.
		char FiringFrames;

		// Without the extension.
		TStringID<24> AltImageFile;

		/*
		**	This is the explicit unit type class constructor.
		*/
		UnitTypeClass(char const * ininame = NULL);
		virtual ~UnitTypeClass() override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual int Fetch_Heap_ID(void) const override;

		static UnitType From_Name(char const * name);
		static void Init(TheaterType ) {};
		static void One_Time(void);
		static UnitTypeClass * Find_Or_Make(char const * name);

		virtual bool Read_INI(CCINIClass const & ini) override;
		virtual Coord const Coord_Fixup(Coord const & coord) const override;
		virtual Point3D Pixel_Dimensions(void) const override;
		virtual Point3D Lepton_Dimensions(void) const override;
		virtual bool Create_And_Place(Cell const & cell, HouseClass * house = NULL) const override;
		virtual ObjectClass * Create_One_Of(HouseClass * house) const override;
		virtual int Repair_Step(void) const override;
		virtual bool Is_Immune_To_EMP(void) const override;
		bool Sinks_When_Destroyed(void) const;
		bool Can_Swim(void) const;

		TPoint2D<int> Turret_Adjust(Dir256 dir, TPoint2D<int> const & xy) const;

		static void const * SmallVisceroidShapes;
		static void const * LargeVisceroidShapes;
};

extern Surface * EightBitSurface;
extern ConvertClass * EightBitDrawer;
