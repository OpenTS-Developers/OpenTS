/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "abstract.h"
#include "coord.h"
#include "index.h"
#include "rect.h"
#include "vector.h"

#include "overlay.hh"
#include "smudge.hh"

class ObjectTypeClass;
class Cell;
class Coord;
class TerrainClass;
class BuildingTypeClass;
template<class T> class DynamicVectorClass;

// What the player last saw in a cell that is now covered by the fog of war.
class FoggedObjectClass : public AbstractClass
{
		typedef AbstractClass BASECLASS;

		friend class CellClass;
		friend void Update_Fogged_Objects(void);

	public:
		FoggedObjectClass(void);
		FoggedObjectClass(Coord const & coord, OverlayType type, int data);
		FoggedObjectClass(Coord const & coord, SmudgeType type, int data);
		FoggedObjectClass(BuildingClass * object, bool fade);
		FoggedObjectClass(TerrainClass * object);
		virtual ~FoggedObjectClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual RTTIType Fetch_RTTI(void) const override;

		virtual void Compute_CRC(CRCEngine &) const override;

		Cell const *Get_Head_Record_Occupy_List(void);
		ObjectTypeClass *Get_Head_Record_Object_Type(void);
		virtual Cell Get_Cell(void);

		static DynamicVectorClass<FoggedObjectClass *> FoggyObjects;

		static IndexClass<int, FoggedObjectClass *> FoggedObjectIndex;

	private:

		struct DrawRecord {
			ObjectTypeClass *TypeClass;

			int FrameNumber;

			// 1 if the building is drawn flat on the ground, despite the name.
			unsigned char HeightAdjust;

			int ZAdjust;

			DrawRecord(ObjectTypeClass *type = NULL, int framenum = 0, int hadjust = 0, int zadjust = 0) :
				TypeClass(type),
				FrameNumber(framenum),
				HeightAdjust(hadjust),
				ZAdjust(zadjust)
			{
			}

			DrawRecord(const DrawRecord &that) :
				TypeClass(that.TypeClass),
				FrameNumber(that.FrameNumber),
				HeightAdjust(that.HeightAdjust),
				ZAdjust(that.ZAdjust)
			{
			}

			bool operator == (DrawRecord const & that) { return(TypeClass == that.TypeClass && FrameNumber == that.FrameNumber); }
			bool operator != (DrawRecord const & that) { return(TypeClass != that.TypeClass || FrameNumber != that.FrameNumber); }

			template<typename S>
			void Serialize(S & stream)
			{
				stream.Serialize(TypeClass);
				stream.Serialize(FrameNumber);
				stream.Serialize(HeightAdjust);
				stream.Serialize(ZAdjust);
			}
		};

	public:
		OverlayType Overlay;

		HouseClass *House;

		int OverlayData;

		RTTIType RTTI;

		Coord Position;

		// In pixels of the whole map.
		Rect BoundingRect;

		// Unused.
		int CellHeight;

		SmudgeType Smudge;

		int SmudgeData;

		// The first one is the building or terrain object. The others are animations of the
		// building.
		DynamicVectorClass<DrawRecord> Records;

		// False for objects that disappear in the fog, such as cloaked buildings.
		bool CanDraw;
};

void Draw_Fogged_Objects(Rect const & rect);
void Update_Fogged_Objects(void);
