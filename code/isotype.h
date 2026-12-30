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
#include "vector.h"

#include "anim.hh"
#include "isotype.hh"
#include "land.hh"

#include <string>

class LightConvertClass;
class Surface;
class ShapeSet;

#pragma pack(4)
struct IsoTileRecord
{
	// Position in the picture of the whole tile, in pixels.
	int X;
	int Y;

	// Offsets in bytes from the start of this record. The pixels of the ground follow directly
	// after it.
	int ExtraOffset;

	int ZDataOffset;

	int ExtraZOffset;

	// The extra picture is the part of a tile that reaches beyond the ground, such as a cliff face.
	int ExtraX;
	int ExtraY;
	int ExtraWidth;
	int ExtraHeight;

	unsigned int IsHasExtraData:1;

	unsigned int IsHasZData:1;

	// The other pictures of the tile show damage, despite the name. They are not picked at random.
	unsigned int IsRandomized:1;

	unsigned int :29;

	// In height levels.
	unsigned char Height;

	// Not a LandType. IsometricTileTypeClass::Land_Type converts it.
	signed char TileType;

	signed char RampType;

	RGBStruct LowColor;
	RGBStruct HighColor;
};
static_assert(sizeof(IsoTileRecord) == 52, "a TMP tile record is 52 bytes on disk");
#pragma pack()

#pragma pack(4)
class IsoTileSet
{
	friend class IsometricTileClass;
	friend class IsometricTileTypeClass;

	public:
		// These return NULL for a position without ground, because a tile does not have to be a
		// full rectangle.
		IsoTileRecord const * Fetch_Record_Pointer(int index) const
		{
			return(Record_At(index % Tile_Count()));
		}
		IsoTileRecord const * Fetch_Record_Pointer_Unsafe(int index) const
		{
			return(Record_At(index));
		}
		IsoTileRecord * Fetch_Record_Pointer_Unsafe(int index)
		{
			return((IsoTileRecord *)Record_At(index));
		}

		/*
		**	Query functions.
		*/

		int Map_Width(void) const { return(MapWidth); }
		int Map_Height(void) const { return(MapHeight); }
		int Tile_Count(void) const { return(MapWidth * MapHeight); }
		int Pixel_Width(void) const { return(Width); }
		int Pixel_Height(void) const { return(Height); }

		int Get_Highest_Height(void) const
		{
			int height = 0;
			for (int index = 0; index < Tile_Count(); ++index) {
				IsoTileRecord const * record = Fetch_Record_Pointer(index);
				if (record != NULL) {
					if (record->Height > height)
						height = record->Height;
				}
			}
			return(height);
		}

	protected:
		int MapWidth;
		int MapHeight;

		int Width;
		int Height;

		// One entry per cell, in bytes from the start of the file. 0 if there is no ground.
		int TileOffsets[1];


	private:
		IsoTileRecord const * Record_At(int index) const
		{
			if (TileOffsets[index] == 0) {
				return(NULL);
			}
			return((IsoTileRecord const *)((unsigned char const *)this + TileOffsets[index]));
		}

	/*
	**	Disallow these operations with an IsoTileSet object.
	*/
	private:
		IsoTileSet(void) {};
		IsoTileSet(IsoTileSet const & rvalue);
		IsoTileSet const & operator = (IsoTileSet const & rvalue);
};
static_assert(sizeof(IsoTileSet) == 20, "the TMP header is 16 bytes on disk, followed by the four-byte tile offsets");
#pragma pack()


/****************************************************************************
**	The tile type objects are controlled by this class. It specifies the form
**	of the tile set for the specified object as well as other related datum.
**	It is derived from the ObjectTypeClass solely for the purpose of scenario
**	editing and creation.
*/
class IsometricTileTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:
		IsometricTileTypeClass(IsometricTileType type = ISOTILE_CLEAR, char const *ininame = NULL, bool skip_registration = false);
		virtual ~IsometricTileTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_ISOTILETYPE);}
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual int Fetch_Heap_ID(void) const override {return(HeapID);};

		virtual void Detach(AbstractClass const * target, bool all = true) override;
		virtual Coord const Coord_Fixup(Coord const & coord) const override;
		virtual bool Create_And_Place(Cell const & cell, HouseClass * house) const override;
		virtual ObjectClass * Create_One_Of(HouseClass *house) const override;
		virtual Cell const * Occupy_List(bool placement=false) const override;

		static IsometricTileType From_Name(char const * name);

		virtual void const * Get_Image_Data(void) const override;

		LandType Land_Type(int tile) const;
		bool Is_Tile_Index_Valid(int tile, bool load);
		bool Load_Tile_Image(void);
		IsometricTileTypeClass *Next_Tile_From_Set(int index);
		static IsometricTileType Fixup_Tile_Type(IsometricTileType current_type);
		static LightConvertClass * Find_Or_Make_Drawer(int r, int g, int b);
		static bool Free_Unused_Drawers(int time_budget_ms, bool force);
		static void Init_Drawers(void);
		static void Read_Control_File(TheaterType theater, bool from_ccfile);
		static void Load_Tiles(bool,bool);
		int Load_Tile_Data(void);
		bool Get_Tile_Pixel_Dimensions(int tile, int & width, int & height);
		int Ramp_Type(int tile) const;
		bool Is_Randomized(int tile) const;
		void Draw_Shadow_Caster(int index, Surface * surf, Point2D pt, Rect rect, int offset);
		Cell const * Shadow_Caster_List(void) const;
		void Draw_Tile(LightConvertClass * drawer, int subtile, Surface & surface, int x, int y, Rect cliprect, int height, int brightness, bool use_z, int cell_variation, bool fill, bool depth_only, bool fog, signed int fog_color) const;
		bool Get_Tile_Image(int tilenum, unsigned char **buffer, int width, int height);
		int Get_Y_Offset(int index);
		static void Clear_Z_Shapes(void);
		unsigned short Preview_Tile_Color(int tile, int level, bool use_high_color);
		unsigned short * Preview_Tile(int tile, int level);
		void Build_Preview_Tiles(void);

		int SubTile_Index(int x, int y) const { return(x + (Width * y)); }

	public:

		IsometricTileType HeapID;

		// Number of the same tile in the other tile set.
		IsometricTileType MarbleMadness;

		IsometricTileType NonMarbleMadness;

		int TileSetBaseID;

		// Per cell of the tile, a low and a high color for each of the height levels 0 to 12.
		DynamicVectorClass<unsigned short *> PreviewTiles;

		// The next variation of this tile, despite the name. This object deletes it.
		IsometricTileTypeClass *NextTileTypeInSet;

		// Unused.
		int ToSnowTheater;

		// Unused.
		int ToTemperateTheater;

		AnimType Anim;
		// Position of the animation in pixels.
		Point2D Offset;
		// The cell of the tile at which the animation plays.
		int AttachesTo;
		int ZAdjust;

		bool IsMorphable;

		bool IsShadowCaster;

		// Unused.
		bool IsAllowToPlace;

		// Stays loaded for random maps, even if no cell uses it yet.
		bool IsRequiredForRMG;

		// Size of the tile in cells.
		int Width;
		int Height;

		// Number of variations from this one on.
		int NumTileTypesInSet;

		// The image comes from a separate file and belongs to this object. Otherwise it is part of
		// a MIX file.
		bool IsFileLoaded;

		std::string Filename;

		bool IsAllowBurrowing;

		bool IsAllowTiberium;

		// Number of cells with this tile. Only counted in Load_Tiles.
		int UseCount;

	public:
		// Number of the first tile of each set, or ISOTILE_INVALID if the theater does not have it.
		static IsometricTileType RampStart;
		static IsometricTileType RampSmooth;
		static IsometricTileType MMRampBase;

		static IsometricTileType ClearTile;

		static IsometricTileType RoughTile;
		static IsometricTileType SandTile;
		static IsometricTileType GreenTile;
		static IsometricTileType PaveTile;

		static IsometricTileType MiscPaveTile;

		static IsometricTileType ClearToRoughLat;
		static IsometricTileType ClearToSandLat;
		static IsometricTileType ClearToGreenLat;
		static IsometricTileType ClearToPaveLat;

		static IsometricTileType HeightBase;
		static IsometricTileType BlackTile;

		static IsometricTileType BridgeSet;
		static IsometricTileType TrainBridgeSet;

		static IsometricTileType CliffSet;

		static IsometricTileType ShorePieces;

		static IsometricTileType WaterSet;

		static IsometricTileType Ice1Set;
		static IsometricTileType Ice2Set;
		static IsometricTileType Ice3Set;

		static IsometricTileType IceShoreSet;

		static IsometricTileType SlopeSetPieces;
		static IsometricTileType SlopeSetPieces2;

		static IsometricTileType MonorailSlopes;

		static IsometricTileType Tunnels;
		static IsometricTileType TrackTunnels;
		static IsometricTileType DirtTunnels;
		static IsometricTileType DirtTrackTunnels;

		static IsometricTileType WaterfallEast;
		static IsometricTileType WaterfallWest;
		static IsometricTileType WaterfallNorth;
		static IsometricTileType WaterfallSouth;

		static IsometricTileType CliffRamps;

		static IsometricTileType PavedRoads;

		static IsometricTileType PavedRoadEnds;

		static IsometricTileType Medians;

		static IsometricTileType RoughGround;

		static IsometricTileType DirtRoadJunction;

		static IsometricTileType DirtRoadCurve;

		static IsometricTileType DirtRoadStraight;

		static IsometricTileType DestroyableCliffs;

		static IsometricTileType WaterCaves;

		static IsometricTileType WaterCliffs;

		static IsometricTileType PavedRoadSlopes;

		static IsometricTileType DirtRoadSlopes;

		static IsometricTileType Rocks;

		static IsometricTileType CrystalTile;

		static IsometricTileType ClearToCrystalLat;

		static IsometricTileType CrystalCliff;

		static IsometricTileType SwampTile;

		static IsometricTileType WaterToSwampLat;

		static IsometricTileType BlueMoldTile;

		static IsometricTileType ClearToBlueMoldLat;

		// Positions within the bridge tile sets, starting at 1.
		static IsometricTileType BridgeTopLeft1;
		static IsometricTileType BridgeTopLeft2;
		static IsometricTileType BridgeBottomRight1;
		static IsometricTileType BridgeBottomRight2;
		static IsometricTileType BridgeTopRight1;
		static IsometricTileType BridgeTopRight2;
		static IsometricTileType BridgeBottomLeft1;
		static IsometricTileType BridgeBottomLeft2;

		static IsometricTileType BridgeMiddle1;

		static IsometricTileType BridgeMiddle2;

		// First tile of each set with ShadowCaster=yes.
		static IsometricTileType ShadowCasterTiles[5];

		static void * CellShadowShapes;

		// A set that got more tiles after old maps were made. Tile numbers from Count on move up by
		// Offset.
		struct TileInsertType {
			int Count;

			int Offset;
		};

		static DynamicVectorClass<TileInsertType *> TileInsertTypes;
};

#define TILE_CLEAR IsometricTileTypeClass::ClearTile

extern ShapeSet * SlopeZShapes[4];

inline IsometricTileType operator += (IsometricTileType & t1, int t2)
{
	t1 = (IsometricTileType)(((int)t1 + (int)t2));
	return(t1);
}

IsometricTileType Pick_Ice_Tile_Set(void);

inline Point2D IsoTile_Dimensions(const IsometricTileTypeClass * isotype)
{
	int w = ((IsoTileSet const *)isotype->Get_Image_Data())->Map_Width();
	int h = ((IsoTileSet const *)isotype->Get_Image_Data())->Map_Height();
	return(Point2D(w,h));
}

inline Point2D IsoTile_Dimensions2(const IsoTileSet * set)
{
	int w = set->Map_Width();
	int h = set->Map_Height();
	return(Point2D(w,h));
}
