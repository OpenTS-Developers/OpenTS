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

/* $Header: /CounterStrike/CELL.H 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : CELL.H                                                       *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : April 29, 1994                                               *
 *                                                                                             *
 *                  Last Update : April 29, 1994   [JLB]                                       *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "_map.h"
#include "abstract.h"
#include "globals.h"
#include "houseset.h"
#include "map.h"
#include "rect.h"

#include "isotype.hh"
#include "land.hh"
#include "mzone.hh"
#include "overlay.hh"
#include "smudge.hh"
#include "tiberium.hh"

class FoggedObjectClass;
class LightConvertClass;
class TagClass;
class TiberiumClass;
class BuildingClass;
class UnitClass;
class TechnoClass;
class TerrainClass;
class IsometricTileTypeClass;
template<class T> class DynamicVectorClass;

typedef DynamicVectorClass<FoggedObjectClass *> FOGGED_OBJECT_LIST;

/****************************************************************************
**	Each cell on the map is controlled by the following structure.
*/
class CellClass : public AbstractClass
{
		typedef AbstractClass BASECLASS;

	public:
		/*
		**	This is the ID number of this cell. By placing the ID number here, it doesn't have
		**	be calculated. Calculating this number requires a divide and would occur about
		**	5.72031 bijillion times per second.
		*/
		Cell CellID;

		FOGGED_OBJECT_LIST * FoggedObjects;

		// The middle cell of the bridge over this cell. NULL on the middle cell itself.
		CellClass * BridgeDeckCell;

		// The palette of the theater, tinted by the light in this cell.
		LightConvertClass * Drawer;

		/*
		**	This contains the icon number and set to use for the base
		**	of the terrain. All rendering on an icon occurs AFTER the icon
		**	specified by this element is rendered. It is the lowest of the low.
		*/
		IsometricTileType ITType;

		TagClass * Tag;

		/*
		**	The second layer of 'terrain' icons is represented by a simple
		**	type number and a value byte. This is sufficient for handling
		**	concrete and walls.
		*/
		OverlayType Overlay;

		/*
		**	This is used to specify any special 'stain' overlay icon. This
		**	typically includes infantry bodies or other temporary marks.
		*/
		SmudgeType Smudge;

		PassabilityType Passability;

		/*
		**	Smudges and walls need to record ownership values. For walls, this
		**	allows adjacent building placement logic to work. For smudges, it
		**	allows building over smudges that are no longer attached to buildings
		**	in addition to fixing the adjacent placement logic.
		*/
		HousesType Owner;

		/*
		**	This flag tells you what type of infantry currently occupy the
		**	cell or are moving into it.
		*/
		HousesType InfType;
		HousesType BridgeInfType;

		int LastRedrawFrame;

		int LastBridgeDrawFrame;
		Rect LastBridgeDrawRect;

		// Number of cloak generators and sensors per player that cover this cell.
		HouseArray<std::uint16_t> CloakCount;
		HouseArray<std::uint16_t> SensorCount;
		// Players with a building within AIBaseSpacing cells.
		HouseSet OccupiedBy;

	private:

		/*
		**	These point to the object(s) that are located in this cell or overlap
		**	this cell.
		*/
		ObjectClass * OccupierPtr;
		ObjectClass * BridgeOccupierPtr;

		/*
		**	The land type of this cell.
		*/
		LandType Land;

	public:

		// 0x10000 is normal.
		int Intensity;
		// Only the light that light sources add to this cell.
		short Ambient;
		// 0 to 2000, 1000 is normal. TileBrightness is for the ground, AltBrightness for the height
		// of a bridge.
		short Brightness;
		short TileBrightness;
		short AltBrightness;
		short RedTint;
		short GreenTint;
		short BlueTint;

		// Index into Tubes.
		int Tube;

		unsigned char LastBridgeDrawRedraws;

		unsigned char IsIceGrowthAllowed;

		unsigned char SubTile;

		// In height levels.
		char Height;

		unsigned char Ramp;

		// How far the picture of the tile reaches above the ground, in height levels.
		char Elevation;

		// Frame of the overlay. For walls, the lower 4 bits are the connected sides and the upper
		// ones the damage.
		unsigned char OverlayData;

		unsigned char SmudgeData;

		// Frames of the shroud and the fog of war over this cell. -1 if it is clear, -2 if it is
		// covered completely.
		char ShadowFrame;
		char FogFrame;

		// Number of objects and walls around this cell.
		unsigned char AdjacentObjectCount;

		/*
		**	This array of bit flags is used to indicate which sub positions
		**	within the cell are either occupied or are soon going to be
		**	occupied. For vehicles, the cells that the vehicle is passing over
		**	will be flagged with the vehicle bit. For infantry, the the sub
		**	position the infantry is stopped at or headed toward will be marked.
		**	The sub positions it passes over will NOT be marked.
		*/
		union {
			struct {
				unsigned Center:1;
				unsigned NW:1;
				unsigned NE:1;
				unsigned SW:1;
				unsigned SE:1;
				unsigned Vehicle:1;		// Reserved for vehicle occupation.
				unsigned Monolith:1;	// Some immovable blockage is in cell.
				unsigned Building:1;	// A building of some time (usually blocks movement).
			} Occupy;
			unsigned char Composite;
		} Flag;

		union {
			struct {
				unsigned Center:1;
				unsigned NW:1;
				unsigned NE:1;
				unsigned SW:1;
				unsigned SE:1;
				unsigned Vehicle:1;		// Reserved for vehicle occupation.
				unsigned Monolith:1;	// Some immovable blockage is in cell.
				unsigned Building:1;	// A building of some time (usually blocks movement).
			} Occupy;
			unsigned char Composite;
		} BridgeFlag;

		/*
		**	Does this cell need to be updated on the radar map?  If something changes in the cell
		**	that might change the radar map imagery, then this flag will be set. It gets cleared
		**	when the cell graphic is updated to the radar map.
		*/
		unsigned IsPlot:1;

		/*
		**	Does this cell contain the special placement cursor graphic?  This graphic is
		**	present when selecting a site for building placement.
		*/
		unsigned IsCursorHere:1;

		/*
		**	A mapped cell has some portion of it visible. Maybe it has a shroud piece
		**	over it and maybe not.
		*/
		HouseSet IsMapped;

		/*
		**	A visible cell means that it is completely visible with no shroud over
		**	it at all.
		*/
		HouseSet IsVisible;

		/*
		 * A visible cell means that it is completely visible with no fog over
		 * it at all.
		 */
		HouseSet IsFogVisible;

		/*
		 * A mapped cell has some portion of it visible. Maybe it has a fog piece
		 * over it and maybe not.
		 */
		HouseSet IsFogMapped;

		/*
		**	Every cell can be assigned a waypoint.  A waypoint can only be assigned
		**	to one cell, and vice-versa.  This bit simply indicates whether this
		**	cell is assigned a waypoint or not.
		*/
		unsigned IsWaypoint:1;

		/*
		**	Is this cell currently under the radar map cursor?  If so then it
		**	needs to be updated whenever the map is updated.
		*/
		unsigned IsRadarCursor:1;

		/*
		**	If this cell contains a house flag, then this will be true. The actual house
		**	flag it contains is specified by the Owner field.
		*/
		unsigned IsFlagged:1;

		/*
		**	This is a working flag used to help keep track of what cells should be
		**	shrouded. By using this flag it allows a single pass through the map
		**	cells for determining shadow regrowth logic.
		*/
		HouseSet IsToShroud;

		/*
		 * This is a working flag used to help keep track of what cells should be
		 * fogged. By using this flag it allows a single pass through the map
		 * cells for determining fog regrowth logic.
		 */
		HouseSet IsToFog;

		// The middle cell of a bridge, which draws the whole width.
		unsigned IsBridgeDeck:1;

		unsigned IsUnderBridge:1;

		// False for the outer row of cells under a bridge, which units on it can't enter.
		unsigned IsBridgeTraversable:1;

		// The bridge over this cell was destroyed.
		unsigned WasUnderBridge:1;

		unsigned IsBridgeEastWest:1;

		// Only used to find the cell under the mouse. One row further than IsUnderBridge.
		unsigned IsBridgeSurface:1;

		// Shows the damaged picture of the tile, if it has one.
		unsigned IsBridgeDamaged:1;

		unsigned IsToGrowIce:1;

		unsigned IsToGrowVeins:1;

		// In the shadow of a bridge or a cliff. Units are drawn darker here.
		unsigned IsOvershadowed:1;

		// The animation of the tile or of the veins plays here.
		unsigned IsAnimAttached:1;

		// Set during pathfinding for cells that another unit is about to use.
		unsigned IsPredictedPath:1;

		// Unused.
		unsigned IsAffectedByEMP:1;

		// A cell tag in this row or column waits for a unit to cross the line.
		unsigned IsHorizontalLine:1;

		unsigned IsVerticalLine:1;

		// Only for the player of this computer.
		unsigned IsFogged:1;

		//----------------------------------------------------------------
		CellClass(void);
		virtual ~CellClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;
		virtual void Compute_CRC(CRCEngine & crc) const override;

		virtual int What_Am_I(void) const override;

		void Detach(AbstractClass const * target);

		virtual RTTIType Fetch_RTTI(void) const override;

		/*
		**	Query functions.
		*/
		LEPTON Get_Height(Point2D const & point = Point2D(CELL_LEPTON_W / 2, CELL_LEPTON_H / 2)) const;
		bool Can_Tiberium_Germinate(TiberiumClass const * tiberium) const;
		bool Can_Tiberium_Grow(void) const;
		bool Can_Tiberium_Spread(void) const;
		bool Is_Bridge_Here(void) const;
		BuildingClass * Cell_Building(void) const;
		Cell Fetch_CellID(void) const {return(CellID);}
		void Set_CellID(Cell const & cell);
		Coord Cell_Coord(void) const;
		Coord Closest_Free_Spot(Coord const & coord, bool any=false, bool bridge=false) const;
		Coord Free_Spot(void) const {return(Closest_Free_Spot(Cell_Coord()));}
		CellClass & Adjacent_Cell(FacingType face) {return((CellClass &)((*((CellClass const *)this)).Adjacent_Cell(face)));}
		CellClass const & Adjacent_Cell(FacingType face) const;
		AircraftClass * Cell_Aircraft(bool bridge=false) const;
		InfantryClass * Cell_Infantry(bool bridge=false) const;
		LandType Land_Type(void) const {return(Land);}
		ObjectClass * Cell_Find_Object(RTTIType rtti, bool bridge=false) const;
		ObjectClass * Cell_Object(Point2D const & xy=Point2D(0, 0), bool bridge=false) const;
		ObjectClass * Cell_Occupier(bool bridge=false) const {return(bridge ? BridgeOccupierPtr : OccupierPtr);}
		ObjectClass * Cell_Bridge_Occupier(void) const { return(BridgeOccupierPtr); }
		TechnoClass * Cell_Techno(Point2D const & xy=Point2D(0, 0), bool bridge=false, TechnoClass const * notthis=NULL) const;
		TerrainClass * Cell_Terrain(bool bridge=false) const;
		UnitClass * Cell_Unit(bool bridge=false) const;
		bool Goodie_Check(FootClass * object);
		bool Is_Clear_To_Build(SpeedType loco = SPEED_TRACK, BuildingTypeClass * what = NULL, HouseClass * who = NULL) const;
		bool Is_Clear_To_Move(SpeedType loco, bool ignoreinfantry, bool ignorevehicles, int zone=-1, MZoneType check=MZONE_NORMAL, int cell_height=-1, bool checkbridge=true) const;
		bool Is_Spot_Free(int spot_index, bool bridge=false) const;
		void Cell_Color(RGBClass & lowcolor, RGBClass & highcolor) const;
		int Preview_Cell_Color(unsigned char & unknown, bool terrainonly) const;
		int Clear_Icon(IsometricTileType type, int seq_length) const;
		static void Reset_Clear_Icon_Pattern(void);
		static int Spot_Index(Coord const & coord);
		bool Has_Tunnel(void) const;
		bool Is_Near_Tunnel_NW(void) const;
		bool Is_Near_Tunnel_ES(void) const;
		bool Can_Enter_Tunnel(FootClass const * foot) const;
		TubeClass * Get_Tunnel(void) const;
		char const * Tiberium_Name(void) const;
		TiberiumType Tiberium_Type_Here(void) const;
		bool Place_Tiberium(TiberiumType tib, int data);
		int Tiberium_Value(void) const;
		LEPTON Occupier_Height(void) const;
		FacingType Bounce_Direction(Coord const & target_coord) const;

		virtual Coord Center_Coord(void) const override;
		virtual Coord As_Coord(void) const override;
		virtual TargetKindType Target_Kind(void) const override;

		bool Is_Cloaked(HouseClass const * house) const;
		bool Is_Sensed(HouseClass const * house) const;
		bool Add_Cloak(HouseClass const * house);
		bool Remove_Cloak(HouseClass const * house);
		void Cloak_Occupiers(void);
		bool Add_Sensor(HouseClass const * house);
		bool Remove_Sensor(HouseClass const * house);
		bool Should_Draw_As_Cloaked(HouseClass const * house) const;

		int Get_Vein_Frame(void) const;
		bool Can_Place_Veins(void);
		void Redraw_Veins(void);
		void Place_Veins(void);
		void Trigger_Veins(void);

		bool Is_Tile_Water(void) const;
		bool Is_Tile_Clear(void) const;
		bool Is_Tile_Ramp(void) const;
		bool Is_Tile_Cliff(void) const;
		bool Is_Tile_Shore(void) const;
		bool Is_Tile_With_Water(void) const;
		bool Is_Tile_Swamp(void) const;
		bool Is_Tile_Misc_Pavement(void) const;
		bool Is_Tile_Pavement(void) const;
		bool Is_Tile_Dirt_Road(void) const;
		bool Is_Tile_Paved_Road(void) const;
		bool Is_Tile_Paved_Road_End(void) const;
		bool Is_Tile_Paved_Road_Slope(void) const;
		bool Is_Tile_Road_Median(void) const;
		bool Is_Tile_Ice(void) const;
		bool Blocks_Ice_Growth(void) const;
		bool Is_Tile_Bridge(void) const;
		bool Is_Tile_Train_Bridge(void) const;
		bool Is_Tile_Clear_To_Sand_LAT(void) const;
		bool Is_Tile_Clear_To_Green_LAT(void) const;
		bool Is_Tile_Destroyable_Cliff(void) const;

		bool Fixup_LAT(void);

		bool Is_Fogged(void) const;
		bool Is_Shrouded(void) const;
		bool Can_Build_Here(void) const;
		int Occupation_Mask(HouseClass const * house) const;

		/*
		**	Object placement and removal flag operations.
		*/
		void Occupy_Down(ObjectClass * object, bool bridge=false);
		void Occupy_Up(ObjectClass * object, bool bridge=false);
		bool Flag_Place(HousesType house);
		bool Flag_Remove(void);

		/*
		**	Display and rendering controls.
		*/
		void Wipe_Depth(Point2D const & point, Rect const & cliprect);
		void Draw_Shroud_And_Fog(Point2D const & point, Rect const & cliprect);
		void Draw_Shadow_Cast(Point2D const & point, Rect const & cliprect);
		void Draw_It(Point2D const & xy, Rect const & cliprect, bool objects=false) const;
		void Shimmer(void);
		void Init_Drawer(LightConvertClass * drawer = NULL, int intensity = 0x10000, int ambient = 0, int brightness = 1000, int tile_brightness = 1000, int alt_brightness = 1000);
		void Pick_Drawer(LightConvertClass * & drawer, int & intensity, int & ambient, int & brightness, int & tile_brightness, int & alt_brightness) const;
		void Inc_Drawer_Ref_Count(LightConvertClass * convert) const;
		void Dec_Drawer_Ref_Count(LightConvertClass * convert) const;
		Rect Overlay_Render_Rect(void) const;
		Rect Overlay_Shadow_Render_Rect(void) const;
		Rect Cell_Render_Rect(void) const;
		bool Draw_Placement_Cursor(Point2D const & xpoint, Rect const & cliprect, bool zeroalpha);
		void Draw_Shroud_Or_Fog_Shape(Point2D const & xpoint, Rect const & cliprect, int index);
		void Draw_Fog_Shape(Point2D const & xpoint, Rect const & cliprect, int index);
		void Draw_Overlay_Shadow(Point2D const & xpoint, Rect const & cliprect);
		void Draw_Overlay(Point2D const & point, Rect const & cliprect);
		Point2D Overlay_Draw_Offset(void) const;
		void Register_As_Dirty(void);
		void Fetch_Icon(IsometricTileTypeClass *& ittype, int& subtile, int * icon, bool doicon) const;

		/*
		**	Maintenance calculation support.
		*/
		bool Grow_Tiberium(void);
		bool Spread_Tiberium(bool forced=false);
		int Tiberium_Adjust(bool pregame=false);
		void Set_Wall_Owner(void);
		void Wall_Update(bool justneighbors=false);
		bool Has_Wall_Or_Gate(OverlayType type=OVERLAY_NONE, FacingType facing=FACING_NONE) const;
		BuildingClass * Get_Gate(void) const;
		void Recalc_Attributes(int cell_height=-1);
		void Remove_Steep_Slope_Tiberium(void);
		void Recalc_Passability(void);
		void Destroy_Bridge(void);
		void On_Bridge_Collapse(void);
		void Set_Under_Bridge(FacingType facing, bool state = true);
		void Set_Under_Rail_Bridge(FacingType facing, bool state = true);
		int  Reduce_Tiberium(int levels);
		int  Reduce_Weed(void);
		int  Reduce_Wall(int damage);
		void Incoming(Coord const & threat=COORD_NONE, bool forced=false, bool nokidding=false, bool bridge=false);
		void Adjust_Threat(HousesType house, int threat_value);
		void Force_New_Slope_For_Occupiers(void) const;
		void Kill_Illegal_Occupiers(void);

		Cell Get_Bridge_Deck_Cell(void) const
		{
			if (IsBridgeDeck) {
				return(Fetch_CellID());
			} else {
				return(BridgeDeckCell->Fetch_CellID());
			}
		}

		CellClass * Get_Bridge_Deck_CellClass(void) const
		{
			CellClass * bridge_deck = NULL;
			if (IsUnderBridge) {
				if (IsBridgeDeck) {
					bridge_deck = &Map[Fetch_CellID()];
				} else {
					bridge_deck = &Map[BridgeDeckCell->Fetch_CellID()];
				}
			}
			return(bridge_deck);
		}

		bool Is_Overlay_Low_Bridge(void) const { return(Overlay >= OVERLAY_LOWBRIDGE_01 && Overlay <= OVERLAY_LOWBRIDGE_26); }
		bool Is_Overlay_Bridge(void) const { return(Overlay == OVERLAY_BRIDGE1 || Overlay == OVERLAY_BRIDGE2); }
		bool Is_Overlay_Rail_Bridge(void) const { return(Overlay == OVERLAY_RAIL_BRIDGE1 || Overlay == OVERLAY_RAIL_BRIDGE2); }

		void Attach_Tag(TagClass *tag);

		void Fog_Cell(void);
		void Unfog_Cell(void);
		void Remove_Fogged_Objects(void);

		void Register_For_Redraw(void);

		bool Can_Burrow_Here(void) const;

		void Init_Light(int & intensity, int & ambient, int & brightness, int & tile_brightness, int & alt_brightness, int & red_tint, int & green_tint, int & blue_tint) const;
		void Recalc_Light(void);

	private:
		CellClass (CellClass const &);
};


inline CellClass * AbstractClass::As_CellClass(void)
{
	return(dynamic_cast<CellClass *>(this));
}


inline CellClass const * AbstractClass::As_CellClass(void) const
{
	return(dynamic_cast<CellClass const *>(this));
}
