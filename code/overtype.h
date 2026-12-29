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

#include "land.hh"
#include "overlay.hh"

class AnimTypeClass;


/****************************************************************************
**	This controls the overlay object types. These object types include walls
**	and concrete. They are always considered to be one icon in size and
**	are processed on an icon by icon basis. This is different from normal
**	templates which can be an arbitrary size. Other than this they are
**	mostly similar to normal templates but with some characteristics of
**	structures (they can be destroyed).
*/
class OverlayTypeClass: public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:
		/*
		**	What overlay is this.
		*/
		OverlayType HeapID;

		/*
		**	What type of ground does this make the cell it occupies?
		*/
		LandType Land;

		AnimTypeClass *CellAnim;

		/*
		**	If this overlay is a wall, how many stages of destruction are there
		**	for this wall type? i.e. sandbags = 2, concrete = 4, etc.
		*/
		int DamageLevels;

		/*
		**	If this overlay is a wall, what amount of damage is necessary
		**	before the wall takes damage?
		*/
		int DamagePoints;

		/*
		**	Is this a wall type overlay?  Wall types change their shape
		**	depending on the existence of adjacent walls of the same type.
		*/
		bool IsWall;

		/*
		**	If this overlay is actually a wall and this wall type is tall enough that
		**	normal ground based straight line weapons will be blocked by it, then this
		**	flag will be true. Brick fences are typical of this type.
		*/
		bool IsHigh;

		/*
		**	If this overlay represents harvestable tiberium, then this flag
		**	will be true.
		*/
		bool IsTiberium;

		/*
		**	Is this a crate? If it is, then goodies may come out of it.
		*/
		bool IsCrate;

		bool IsCrateTrigger;

		bool IsNoUseTileLandType;

		bool IsVeinholeMonster;

		bool IsVeins;

		// The artwork is loaded from its own file and belongs to this type.
		bool DemandLoad;

		bool IsExplosive;

		bool IsChainReaction;

		// Other overlays can't replace this one during the game.
		bool IsOverrides;

		bool IsDrawFlat;

		bool IsARock;

		bool IsBuildableOver;

		//----------------------------------------------------------
		OverlayTypeClass(char const * ininame = NULL);
		~OverlayTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		static OverlayTypeClass * Find_Or_Make(char const * name);
		static OverlayType From_Name(char const * name);
		static void Init(TheaterType);
		static void Load_Uncached_Art(TheaterType theater);
		static void Prep_For_Add(void);

		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_OVERLAYTYPE);}
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual Coord const Coord_Fixup(Coord const & coord) const override;
		virtual bool Create_And_Place(Cell const & cell, HouseClass * house) const override;
		virtual ObjectClass * Create_One_Of(HouseClass *) const override;
		virtual Cell const * Occupy_List(bool placement=false) const override;
		virtual void Draw_It(Point2D const & point, Rect const & cliprect, int data) const;

		virtual bool Read_INI(CCINIClass const & ini) override;

		RGBClass Get_Radar_Color(int shape) const;

		bool Can_Build_Over(void) const {return(IsBuildableOver && !IsWall);}

	private:
		void Load_Uncached_Image(TheaterType theater);
		void Uncached_Image_Name(char * fullname, TheaterType theater) const;
};
