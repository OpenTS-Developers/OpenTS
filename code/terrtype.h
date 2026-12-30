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
#include "rgb.h"

#include "bsize.hh"
#include "terrain.hh"
#include "theater.hh"


/****************************************************************************
**	These are the different TYPES of terrain objects. Every terrain object must
**	be one of these types.
*/
class TerrainTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:
		/*
		**	Which terrain object does this class type represent.
		*/
		TerrainType HeapID;

		BSizeType Foundation;

		RGBClass RadarColor;

		int AnimationRate;
		// Chance per game frame, from 0 to 1.
		float AnimationProbability;

		// In pixels.
		int YDrawFudge;

		int TiberiumToSpawn;

		// Bits 0 to 2 are the infantry spots 2 to 4 of the cell.
		int TemperateOccupationBits;
		int SnowOccupationBits;

		/*
		**	Does this terrain object get placed on the water instead of the ground?
		*/
		bool IsWaterBased;

		/*
		**	Does this terrain object spawn the growth of Tiberium? Blossom trees are
		**	a good example of this.
		*/
		bool IsTiberiumSpawn;

		/*
		**	If this terrain object is flammable (such as trees are) then this
		**	flag will be true. Flammable objects can catch fire if damaged by
		**	flame type weapons.
		*/
		bool IsFlammable;

		bool IsAnimated;

		bool IsVeinhole;

		//----------------------------------------------------------------
		TerrainTypeClass(char const * ininame = NULL);
		virtual ~TerrainTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine &) const override;
		virtual int Fetch_Heap_ID(void) const override;

		static TerrainType From_Name(char const * name);
		static TerrainTypeClass * Find_Or_Make(const char * name);
		static void Init(TheaterType theater = THEATER_FIRST);
		static void One_Time(void){}

		virtual bool Read_INI(CCINIClass const & ini) override;
		virtual Coord const Coord_Fixup(Coord const & coord) const override;
		virtual bool Create_And_Place(Cell const & cell, HouseClass * house) const override;
		virtual ObjectClass * Create_One_Of(HouseClass *) const override;
		virtual Cell const * Occupy_List(bool placement=false) const override;

	private:
		Cell const * Occupy;
};
