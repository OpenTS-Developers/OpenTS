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

#include "coord.h"
#include "vector.h"

#include <map>
#include <set>
#include <utility>

#include "passblty.hh"

/**********************************************************************
**	A base is broken up into several zones. This type enumerates the
**	various zones.
*/
enum ZoneType {
	ZONE_NONE=-1,

	ZONE_CORE,			// Center of base.
	ZONE_NORTH,			// North section.
	ZONE_EAST,			// East section.
	ZONE_SOUTH,			// South section.
	ZONE_WEST,			// West section.

	ZONE_COUNT,
	ZONE_FIRST=0,
};


// For pathfinding, the map is divided into blocks. A subzone is a connected area inside one block.
enum SubzoneLevelType {
	SUBZONE_FINE,	// Blocks of 2x2 cells.
	SUBZONE_ROUGH,	// 4x4
	SUBZONE_COARSE,	// 8x8
	SUBZONE_COUNT
};



struct ZoneConnectionClass
{
	public:
		ZoneConnectionClass(void) : From(0,0), To(0,0), IsPassable(false), Type(-1) {}
		ZoneConnectionClass(ZoneConnectionClass &that) : From(that.From), To(that.To), IsPassable(that.IsPassable), Type(that.Type) {}

		bool operator==(const ZoneConnectionClass & that) const { return(From == that.From && To == that.To); }
		bool operator!=(const ZoneConnectionClass & that) const { return(From != that.From || To != that.To); }

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(From);
			stream.Serialize(To);
			stream.Serialize(IsPassable);
			stream.Serialize(Type);
		}

	public:
		// From is the western or northern end of a bridge. Both are cells of the middle lane.
		Cell From;
		Cell To;

		bool IsPassable;	// False while a part of the bridge is destroyed.

		int Type;	// 0 is a high bridge, 1 a tunnel.
};


struct CellZoneStruct
{
	unsigned char Passability;	// A PassabilityType.

	unsigned char Height;	// In levels.

	unsigned short Padding;

	int ZoneID;	// 0 outside the playable area.

	CellZoneStruct(void) : Passability(PASSABLE_OUTSIDE), Height(0), Padding(0), ZoneID(0) {}
};


struct CellSubzoneStruct
{
	int SubzoneID[SUBZONE_COUNT];	// An index into SubzoneTracking, 0 for none.

	int ZoneID;

	unsigned char Height;

	char Unused1;

	// Carries the cell's subzones to or from a save game.
	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(SubzoneID);
		stream.Serialize(ZoneID);
		stream.Serialize(Height);
	}
};


struct SubzoneConnectionStruct
{
	SubzoneConnectionStruct(void) : SubzoneID(0), IsCrossBlock(false) {}
	SubzoneConnectionStruct(SubzoneConnectionStruct const &that) : SubzoneID(that.SubzoneID), IsCrossBlock(that.IsCrossBlock) {}

	bool operator==(const SubzoneConnectionStruct & that) const { return(SubzoneID == that.SubzoneID); }
	bool operator!=(const SubzoneConnectionStruct & that) const { return(SubzoneID != that.SubzoneID); }

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(SubzoneID);
		stream.Serialize(IsCrossBlock);
	}

	int SubzoneID;

	// The link leads diagonally past the left or right side of the block. This costs a little more.
	bool IsCrossBlock;
};


struct SubzoneTrackingStruct
{
	SubzoneTrackingStruct(void)
	{
		Connections.Clear();
		ParentSubzoneID = 0;
		Passability = PASSABLE_LAND;
		ThreatRegion = 0;
	}

	bool operator==(const SubzoneTrackingStruct & that) const { return(ParentSubzoneID == that.ParentSubzoneID && Passability == that.Passability); }
	bool operator!=(const SubzoneTrackingStruct & that) const { return(ParentSubzoneID != that.ParentSubzoneID || Passability != that.Passability); }

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Connections);
		stream.Serialize(ParentSubzoneID);
		stream.Serialize(Passability);
		stream.Serialize(ThreatRegion);
	}

	DynamicVectorClass<SubzoneConnectionStruct> Connections;

	int ParentSubzoneID;	// On the next coarser level, 0 on the coarsest.

	PassabilityType Passability;

	int ThreatRegion;	// An index into HouseClass::Regions.
};

using ZonePair = std::pair<int, int>;

using ZonePairSet = std::set<ZonePair>;

// The value is IsCrossBlock of the link. Pathfinding uses the links in this order, so keep the map
// sorted.
using SubzoneLinkStaging = std::map<ZonePair, bool>;
