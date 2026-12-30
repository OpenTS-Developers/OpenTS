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

#include "always.h"

#include "mapgen.h"

#include "_map.h"
#include "_palette.h"
#include "_rules.h"
#include "_tactica.h"
#include "animtype.h"
#include "astar.h"
#include "building.h"
#include "builtype.h"
#include "ccrand.h"
#include "cell.h"
#include "conquer.h"
#include "coord.h"
#include "data.h"
#include "dbgprint.h"
#include "detmath.h"
#include "gamedirs.h"
#include "house.h"
#include "houstype.h"
#include "incdec.h"
#include "infantry.h"
#include "infatype.h"
#include "init.h"
#include "inline.h"
#include "isotype.h"
#include "language/language.h"
#include "netshare.h"
#include "nodes.h"
#include "overtype.h"
#include "pcx.h"
#include "priority.h"
#include "progress.h"
#include "rules.h"
#include "smartdeform.h"
#include "smudtype.h"
#include "tactical.h"
#include "tagtype.h"
#include "terrain.h"
#include "terrtype.h"
#include "waypoint.hh"
#include "tiberium.h"
#include "trigtype.h"
#include "ui/screens/mapgen/uimapgen.h"
#include "unit.h"
#include "unittype.h"
#include "vector.h"
#include "vein.h"
#include "wdtnet.h"
#include "worlddom.h"

#include "ramp.hh"

#include <algorithm>
#include <deque>
#include <optional>
#include <vector>


bool (*RMGCallback)() = MapGen_Call_Back;



double Random_Fraction(void);
unsigned int Pick_Random_UInt(unsigned int minval, unsigned int maxval);
DynamicVectorClass<Cell> * Pick_Spread_Cells(DynamicVectorClass<Cell> & cells);

MapGeneratorClass RandomMapGen;

// All players generate the map from the same seed, so use no other random numbers here. The two
// macros round differently. If you replace one with the other, the seeds give different maps.
Random2Class RMGRandom;
#define RMG_RANDOM_DOUBLE(max_value) ((unsigned int)RMGRandom() * (double)(max_value)) * (1.0 / UINT_MAX)
#define RMG_RANDOM_DOUBLE2(max_value) ((unsigned int)RMGRandom() * (1.0 / UINT_MAX)) * (double)(max_value)

double Sample_Normal(double mean, double standard_dev);



// A place where a road leaves a tile: the cell within the tile, and the direction.
struct DirtRoadLink {
	DirtRoadLink(void);
	DirtRoadLink(Cell const & cell, FacingType dir);
	DirtRoadLink(DirtRoadLink const & that);

	Cell Offset;
	FacingType Facing;
};


struct DirtRoadTile {
	DirtRoadTile(DirtRoadLink const & link1);
	DirtRoadTile(DirtRoadLink const & link1, DirtRoadLink const & link2);
	DirtRoadTile(DirtRoadLink const & link1, DirtRoadLink const & link2, DirtRoadLink const & link3);
	DirtRoadTile(DirtRoadLink const & link1, DirtRoadLink const & link2, DirtRoadLink const & link3, DirtRoadLink const & link4);
	DirtRoadTile(void);
	~DirtRoadTile(void);

	int Count;
	DirtRoadLink * Links;
	IsometricTileType ITType;
};


// An open end of a dirt road. Tile continues the road. If nothing can be connected to Tile, CapTile
// is placed instead and ends the road.
struct DirtRoadNode {
	DirtRoadNode(void);
	DirtRoadNode(IsometricTileType road_tile, Cell const & origin, IsometricTileType cap_tile, Cell const & cap_origin, int link_index);
	DirtRoadNode(DirtRoadNode const & that);

	IsometricTileType Tile;
	Cell Origin;
	IsometricTileType CapTile;
	Cell CapOrigin;
	int BackLinkIndex;	// The link to the previous tile, or -1 for the first tile.
};


extern DirtRoadTile DirtRoadTiles[];


// Mean 0 and standard deviation 1. Every calculation gives two numbers. Spare is the second one.
class NormalDistribution
{
	public:
		NormalDistribution(double (*function)(void));
		double operator() (void);

		bool HasSpare;
		double Spare;
		double (*Rand)(void);
};


NormalDistribution RMGGaussian(Random_Fraction);

int MapRegionClass::MapStartDiagonal;
int MapRegionClass::MapEndDiagonal;

MapRegionClass::CellData *RMGCellData;

int MapRegionClass::TotalCount;

DynamicVectorClass<MapRegionClass *> MapRegionClass::MapRegions;
DynamicVectorClass<Cell> * TiberiumLayoutCells;


MapRegionClass::CellData::CellData(void) :
	CellID(0,0),
	HillHeight(0),
	HillVolatility(0),
	GreenTileChance(0),
	SandTileChance(0),
	RoughTileChance(0),
	ForestChance(0),
	RegionID(0),
	SpreadID(0),
	WaterMask(-1),
	Interior(false),
	Inviolate(false),
	TilePlaced(false),
	Forested(false),
	Iced(false),
	InFillArea(false),
	InFillReach(true),
	CanExpand(false)
{
	//nothing
}

void Init_Dirt_Roads(void);
int Dirt_Road_Tile_Index(IsometricTileType ittype);


Cell MapRegionClass::Pick_Random_Map_Cell(void)
{
	int grid_size = MapCellStride * MapCellStride;
	unsigned int index;
	do {
		index = Pick_Random_UInt(0, grid_size - 1);
	} while (RMGCellData[index].CellID == Cell(0,0));
	return(RMGCellData[index].CellID);
}


/// <summary>
/// Returns Cell(0, 0) if 200 random cells weren't clear.
/// </summary>
Cell MapRegionClass::Pick_Random_Clear_Map_Cell(void)
{
	int tries = 0;
	while (true) {
		Cell cell = Pick_Random_Map_Cell();
		if (++tries > 200) {
			return(Cell(0,0));
		}
		if (Map[cell].Is_Tile_Clear()) {
			return(cell);
		}
	}
}


MapRegionClass::MapRegionClass(Cell cell) :
	NeighborRegions(0),
	ID(TotalCount),
	CellCount(0),
	CellHeight(Map[cell].Height),
	ContainsWater(Map[cell].Is_Tile_With_Water()),
	Position(cell),
	Unsplittable(false),
	HasConnections(true),
	Discardable(false),
	Cells(),
	RegionBounds(0,0,0,0)
{
	Cells.Set_Growth_Step(100000);

	TotalCount++;
	MapRegions.Add(this);
}


MapRegionClass::~MapRegionClass(void)
{
	MapRegions.Delete(this);
}


void MapRegionClass::Delete_All_Regions(void)
{
	MapRegionClass::TotalCount = 0;

	if (TiberiumLayoutCells != NULL) {
		delete TiberiumLayoutCells;
		TiberiumLayoutCells = NULL;
	}

	for (int i = MapRegionClass::MapRegions.Count() - 1; i >= 0; i--) {
		MapRegionClass * region = MapRegionClass::MapRegions[i];
		if (region != NULL) {
			delete region;
		}
	}
}


bool MapRegionClass::CellData::Is_Not_Inviolate(Cell const &cell)
{
	return(!MapRegionClass::Get_Cell_Data(cell).Inviolate);
}


bool MapRegionClass::CellData::Is_Interior(Cell const &cell)
{
	return(MapRegionClass::Get_Cell_Data(cell).Interior);
}


void MapRegionClass::CellData::Set_Inviolate(Cell const &cell)
{
	MapRegionClass::Get_Cell_Data(cell).Inviolate = true;
}


void MapRegionClass::CellData::Clear_Inviolate(Cell const &cell)
{
	MapRegionClass::Get_Cell_Data(cell).Inviolate = false;
}


void MapRegionClass::CellData::Clear_Inviolates(void)
{
	int grid_size = MapCellStride * MapCellStride;
	for (int i = 0; i < grid_size; i++) {
		MapRegionClass::Get_Cell_Data(grid_size).Inviolate = false;
	}
}


MapRegionClass::CellData & MapRegionClass::Get_Cell_Data(Cell const & cell)
{
	return(RMGCellData[cell.X + cell.Y * MapCellStride]);
}


MapRegionClass::CellData & MapRegionClass::Get_Cell_Data(int index)
{
	return(RMGCellData[index]);
}


void MapRegionClass::Recount_Cells(void)
{
	CellCount = 0;
	int grid_size = MapCellStride * MapCellStride;

	for (int i = 0; i < grid_size; i++) {
		if (RMGCellData[i].RegionID == ID && RMGCellData[i].CellID != Cell(0,0)) {
			CellCount++;
		}
	}
}


Cell MapRegionClass::Pick_Random_Cell(void)
{
	int grid_size = MapCellStride * MapCellStride;
	unsigned int index = 0;
	do {
		index = Pick_Random_UInt(0, grid_size - 1);
	} while (RMGCellData[index].RegionID != ID || RMGCellData[index].CellID == Cell(0,0));

	return(RMGCellData[index].CellID);
}


/// <summary>
/// Returns Cell(0, 0) if 200 random cells weren't clear.
/// </summary>
Cell MapRegionClass::Pick_Random_Clear_Cell(void)
{
	int tries = 0;
	while (true) {
		Cell cell = Pick_Random_Cell();
		if (++tries > 200) {
			return(Cell(0,0));
		}
		if (Map[cell].Is_Tile_Clear()) {
			return(cell);
		}
	}
}


// Unused.
Cell MapRegionClass::Pick_Random_Clear_Interior_Cell(void)
{
	MapRegionClass::CellData & data = RMGCellData[0];
	int grid_size = MapCellStride * MapCellStride;
	int tries = 0;
	while (true) {
		data = RMGCellData[Pick_Random_UInt(0, grid_size - 1)];
		if (++tries >= 100) {
			return(Cell(0,0));
		}
		if (data.RegionID == ID && data.CellID != Cell(0, 0) && data.Interior) {
			if (Map[data.CellID].Is_Tile_Clear()) {
				break;
			}
		}
	}
	return(data.CellID);
}


/// <summary>
/// Returns Cell(0, 0) if no cell was found.
/// </summary>
/// <param name="region_id">-1 for any region.</param>
Cell MapRegionClass::Pick_Random_Clear_Cell_In_Zone(int zone, int region_id)
{
	MapRegionClass::CellData & data = RMGCellData[0];
	int grid_size = MapCellStride * MapCellStride;
	int tries = 0;
	Cell c(0,0);
	while (true) {
		data = RMGCellData[Pick_Random_UInt(0, grid_size - 1)];
		if (++tries >= 100) {
			return(c);
		}
		CellClass & cellref = Map[data.CellID];
		if (data.CellID != c
				&& Map.Get_Cell_Zone(cellref.CellID, MZONE_NORMAL, false) == zone
				&& cellref.Is_Tile_Clear()
				&& (region_id == -1 || data.RegionID == region_id)) {
			return(data.CellID);
		}
	}
	return(c);
}


// Sets -1, but MapGeneratorClass::Clear_Cell_Data_Spreads sets 0.
void MapRegionClass::CellData::Reset_Spreads(bool)
{
	int grid_size = MapCellStride * MapCellStride;
	for (int i = 0; i < grid_size; i++) {
		RMGCellData[i].SpreadID = -1;
	}
}


// The cell with the lowest score is used first. ref_angle is in radians and counterclockwise.
double MapRegionClass::Get_Angle_Score(const Cell & cell1, const Cell & cell2, double ref_angle)
{
	static const double _angle_weight = 1.5;
	static const double _length_weight = 0.15;

	int dx = cell2.X - cell1.X;
	int dy = cell2.Y - cell1.Y;

	double length = std::sqrt((double)(dx * dx + dy * dy));

	double angle = (dx != 0) ? DetMath::atan(-((double)dy / (double)dx)) : M_PI_2;
	if (dx < 0) {
		angle += M_PI;
	}

	double angle_diff = fabs(angle - ref_angle);
	while (angle_diff >= M_PI * 2) {
		angle_diff -= M_PI * 2;
	}
	if (angle_diff > M_PI) {
		angle_diff = M_PI * 2 - angle_diff;
	}

	return(RMG_RANDOM_DOUBLE2(2.5) + _length_weight * length + _angle_weight * angle_diff);
}


/// <summary>
/// The region has all connected cells at the same height, either land or water. Returns NULL if it
/// had less than 75 cells of land and was merged into a neighbor.
/// </summary>
MapRegionClass *MapRegionClass::Create_Region_From_Cell(CellClass *cptr)
{
	int i;
	int region_id = MapRegionClass::TotalCount;

	DynamicVectorClass<Cell> cells;
	cells.Set_Growth_Step(50000);
	cells.Add(cptr->Fetch_CellID());

	bool has_water = cptr->Is_Tile_With_Water() || cptr->Is_Tile_Swamp();
	int cell_height = cptr->Height;
	int processed_count = 0;

	// Find the connected cells.
	while (cells.Count()) {
		Cell cell = cells[cells.Count() - 1];
		cells.Delete_Index(cells.Count() - 1);

		CellData::Set_Spread(cell, region_id);
		CellData::Set_Region(cell, region_id);

		Cell ncell;
		for (i = 0; i < FACING_COUNT; i++) {
			ncell = Adjacent_Cell(cell, (FacingType)i);
			CellData & ndata = MapRegionClass::Get_Cell_Data(ncell);
			if (My_In_Radar(ncell)) {
				if (ndata.RegionID == -1 && ndata.SpreadID != region_id) {
					ndata.SpreadID = region_id;
					if (Map[ncell].Height == cell_height) {
						int n_has_water = Map[ncell].Is_Tile_With_Water() || Map[ncell].Is_Tile_Swamp();
						if (!(has_water ^ n_has_water)) {
							cells.Add(ncell);
						}
					}
				}
			}
		}

		processed_count++;
	}

	// Merge a small region into a neighbor.
	if (processed_count < 75 && !has_water) {
		bool reset_done = false;

		if (region_id == 0) {
			DynamicVectorClass<Cell> * region_cells = RandomMapGen.Build_Region_Border_Cell_List(0);
			Cell region_cell = (*region_cells)[Pick_Random_UInt(0, region_cells->Count() - 1)];

			Cell ncell;
			for (i = 0; i < FACING_COUNT; i++) {
				ncell = Adjacent_Cell(region_cell, (FacingType)i);
				if (My_In_Radar(ncell)) {
					if (Map[ncell].Height != Map[region_cell].Height && !Map[ncell].Is_Tile_With_Water()) {
						int height = Map[ncell].Height;

						Map.Reset_Iterator();
						for (CellClass *iter = Map.Iterate(); iter; iter = Map.Iterate()) {
							CellData & idata = MapRegionClass::Get_Cell_Data(iter->Fetch_CellID());
							if (idata.RegionID == 0) {
								idata.RegionID = -1;
								idata.CanExpand = false;
								iter->ITType = ISOTILE_CLEAR;
								iter->SubTile = 0;
								iter->Height = (height == -1) ? RandomMapGen.CellHeight : height;
							}
						}

						reset_done = true;
						break;
					}
				}
			}

			delete region_cells;
		} else {
			Cell seed = cptr->Fetch_CellID();
			Cell side_cell;
			side_cell = Cell(seed.X - 1, seed.Y);
			if (!My_In_Radar(side_cell)) {
				side_cell = Cell(seed.X, seed.Y - 1);
			}

			if (My_In_Radar(side_cell)) {
				int id = CellData::Get_Region(side_cell);
				int height = Map[side_cell].Height;

				Map.Reset_Iterator();
				CellClass *iter = Map.Iterate();
				while (iter != NULL) {
					CellData & idata = MapRegionClass::Get_Cell_Data(iter->Fetch_CellID());
					if (idata.RegionID == region_id) {
						idata.RegionID = id;
						idata.CanExpand = false;
						iter->ITType = ISOTILE_CLEAR;
						iter->SubTile = 0;
						iter->Height = (height == -1) ? RandomMapGen.CellHeight : height;
					}
					iter = Map.Iterate();
				}

				reset_done = true;
			}
		}

		if (reset_done) {
			return(NULL);
		}
	}

	// Create the region.
	MapRegionClass * region = new MapRegionClass(cptr->Fetch_CellID());
	region->CellHeight = cell_height;
	region->ContainsWater = has_water;
	region->CellCount = 0;
	region->Recount_Cells();
	return(region);
}


void MapRegionClass::Destroy_Cell_Regions(void)
{
	if (RMGCellData != NULL) {
		int grid_size = MapCellStride * MapCellStride;
		for (int i = 0; i < grid_size; i++) {
			RMGCellData[i].RegionID = -1;
			RMGCellData[i].SpreadID = -1;
		}
	}

	for (int i = MapRegionClass::MapRegions.Count() - 1; i >= 0; i--) {
		MapRegionClass * region = MapRegionClass::MapRegions[i];
		if (region != NULL) {
			delete region;
		}
	}

	MapRegionClass::TotalCount = 0;
}


void MapRegionClass::Create_Water_Regions(void)
{
	int grid_size = MapCellStride * MapCellStride;

	for (int i = 0; i < grid_size; i++) {
		Cell cell = RMGCellData[i].CellID;
		CellClass *cptr = &Map[cell];
		if (RMGCellData[i].RegionID == -1 && RMGCellData[i].CellID != Cell(0,0)) {
			if (cptr->Is_Tile_With_Water() || cptr->Is_Tile_Swamp()) {
				Create_Region_From_Cell(cptr);
			}
		}
	}
}


void MapRegionClass::Create_Land_Regions(bool unsplittable)
{
	int grid_size = MapCellStride * MapCellStride;

	for (int i = 0; i < grid_size; i++) {
		if (RMGCellData[i].RegionID == -1 && RMGCellData[i].CellID != Cell(0,0)) {
			CellClass *cptr = &Map[RMGCellData[i].CellID];
			MapRegionClass *rgn = Create_Region_From_Cell(cptr);
			if (rgn != NULL) {
				rgn->Unsplittable = unsplittable;
			}
		}
	}
}


void MapRegionClass::CellData::Set_Region(Cell const &cell, int region_id)
{
	if (RMGCellData != NULL) {
		CellData & data = MapRegionClass::Get_Cell_Data(cell);
		data.RegionID = region_id;
	}
}


int MapRegionClass::CellData::Get_Region(Cell const &cell)
{
	if (RMGCellData == NULL) {
		return(-1);
	}
	return(MapRegionClass::Get_Cell_Data(cell).RegionID);
}


void MapRegionClass::CellData::Set_Spread(Cell const &cell, int patch_id)
{
	MapRegionClass::Get_Cell_Data(cell).SpreadID = patch_id;
}


int MapRegionClass::CellData::Get_Spread(Cell const &cell)
{
	return(MapRegionClass::Get_Cell_Data(cell).SpreadID);
}


void MapRegionClass::Clear_Cells(int new_id, int cell_height)
{
	int grid_size = MapCellStride * MapCellStride;

	for (int i = 0; i < grid_size; i++) {
		if (RMGCellData[i].RegionID == ID) {
			RMGCellData[i].RegionID = new_id;
			RMGCellData[i].CanExpand = false;
			Cell cell = RMGCellData[i].CellID;
			CellClass *cptr = &Map[cell];
			cptr->ITType = ISOTILE_CLEAR;
			cptr->SubTile = 0;
			if (cell_height != -1) {
				cptr->Height = cell_height;
			}
		}
	}
	CellCount = 0;
}


void MapRegionClass::Reassign_Border_Cells(int rings, unsigned int region_id)
{
	DynamicVectorClass<Cell> * cells = Build_Border_Cell_List();
	if (rings > 1) {
		CellData::Reset_Spreads(false);
	}

	for (int i = 0; i < rings; i++) {

		for (int j = cells->Count() - 1; j >= 0; j--) {
			Cell c = (*cells)[j];
			CellData::Set_Region(c, region_id);
		}

		if (i < rings - 1) {
			DynamicVectorClass<Cell> * ncells = new DynamicVectorClass<Cell>;
			ncells->Set_Growth_Step(cells->Count());

			for (int k = cells->Count() - 1; k >= 0; k--) {
				Cell cell = (*cells)[k];
				for (int dir = 0; dir < FACING_COUNT; dir++) {
					Cell ncell = Adjacent_Cell(cell, (FacingType)dir);
					if (My_In_Radar(ncell)) {
						MapRegionClass::CellData * data = &MapRegionClass::Get_Cell_Data(ncell);
						if (data->RegionID == ID && data->SpreadID != i + 1) {
							ncells->Add(ncell);
							data->SpreadID = i + 1;
						}
					}
				}
			}
			delete cells;
			cells = ncells;
		}
	}

	delete cells;

	if (rings > 1) {
		CellData::Reset_Spreads(false);
	}
}


/// <summary>
/// Delete the result.
/// </summary>
DynamicVectorClass<Cell> *MapRegionClass::Build_Border_Cell_List(void)
{
	DynamicVectorClass<Cell> *cells = new DynamicVectorClass<Cell>;

	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();

	while (cptr != NULL) {

		if (CellData::Get_Region(cptr->Fetch_CellID()) == ID) {
			bool add = false;

			for (int facing = FACING_FIRST; facing < FACING_COUNT; facing++) {
				Cell ncell = cptr->Adjacent_Cell((FacingType)facing).Fetch_CellID();
				if (My_In_Radar(ncell)) {
					if (CellData::Get_Region(ncell) != ID) {
						add = true;
					}
				}
			}

			if (add) {
				cells->Add(cptr->Fetch_CellID());
			}
		}

		cptr = Map.Iterate();
	}

	return(cells);
}


void MapRegionClass::Increase_Height(char cell_height)
{
	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		int rid = CellData::Get_Region(cptr->Fetch_CellID());
		if (rid == ID) {
			cptr->Height += cell_height;
		}
		cptr = Map.Iterate();
	}
}


/// <summary>
/// Replaces this region with smaller ones. If this returns true, delete the region.
/// </summary>
bool MapRegionClass::Split_Region(void)
{
	int i, j;

	if (Unsplittable) {
		return(false);
	}

	int heap_size = (2 * CellCount) + 10;
	PriorityQueueClass<CellNode> queue((2 * CellCount) + 10);
	queue.Clear();

	CellData::Reset_Spreads(false);

	int spread_count = 0;
	// Select an eighth to a third of the cells, in a random direction. The region is -3 for them
	// and -2 for the others.
	for (i = Cells.Count() - 1; i >= 0; i--) {
		MapRegionClass::Get_Cell_Data(Cells[i]).RegionID = -2;
	}

	unsigned int target_count = Pick_Random_UInt(CellCount / 8, CellCount / 3);
	unsigned int seed_index = Pick_Random_UInt(0, Cells.Count() - 1);

	Cell seed = Cells[seed_index];
	CellNode seed_node;
	seed_node.Element = seed;
	seed_node.Score = 0.0f;
	MapRegionClass::Get_Cell_Data(seed).SpreadID = -3;
	queue.Insert(seed_node);

	std::optional<CellNode> node = queue.Extract_Min();
	double dist = (unsigned int)RMGRandom() * (DEG_TO_RAD(360) / UINT_MAX);

	while (node) {
		if (spread_count >= (int)target_count) {
			break;
		}

		CellData::Set_Region(node->Element, -3);

		int cell_index = node->Element.X + MapCellStride * node->Element.Y;

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = (FacingType)(dir + FACING_90)) {
			Cell ncell = Adjacent_Cell(node->Element, dir);
			if (My_In_Radar(ncell)) {
				if (CellData::Get_Region(ncell) == -2 && CellData::Get_Spread(ncell) != -3 && Map[ncell].Is_Tile_Clear()) {
					CellNode newnode;
					newnode.Element = ncell;
					newnode.Score = Get_Angle_Score(seed, ncell, dist);
					MapRegionClass::Get_Cell_Data(cell_index + AStarFacingToOffset[dir]).SpreadID = -3;
					queue.Insert(newnode);
				}
			}
		}

		spread_count++;
		dist += Sample_Normal(0, DEG_TO_RAD(22.5));
		node = queue.Extract_Min();
	}

	CellData::Reset_Spreads(false);

	std::optional<CellNode> remaining = queue.Extract_Min();
	DynamicVectorClass<Cell> ncells;

	while (remaining) {
		Cell c = remaining->Element;
		MapRegionClass::Get_Cell_Data(c).RegionID = -3;
		remaining = queue.Extract_Min();
	}


	// Create a region for every connected group of cells.
	DynamicVectorClass<MapRegionClass *> new_regions;
	for (i = Cells.Count() - 1; i >= 0; i--) {
		Cell cell = Cells[i];
		int cell_index = cell.X + MapCellStride * cell.Y;
		if (MapRegionClass::Get_Cell_Data(cell_index).RegionID < -1) {
			int old_id = MapRegionClass::Get_Cell_Data(cell_index).RegionID;

			MapRegionClass * region = new MapRegionClass(cell);
			region->Cells.Add(cell);
			region->CellCount++;
			new_regions.Add(region);
			MapRegionClass::Get_Cell_Data(cell_index).RegionID = region->ID;

			DynamicVectorClass<Cell> open;
			open.Set_Growth_Step(100000);
			open.Add(cell);

			while (open.Count() != 0) {
				int index = open.Count() - 1;
				Cell c = open[index];
				open.Delete_Index(index);

				for (int m = 0; m < FACING_COUNT; m++) {
					Cell ncell = Adjacent_Cell(c, (FacingType)m);
					if (My_In_Radar(ncell)) {
						CellData & ndata = MapRegionClass::Get_Cell_Data(ncell);
						if (ndata.RegionID == old_id) {
							region->Cells.Add(ncell);
							region->CellCount++;
							ndata.RegionID = region->ID;
							open.Add(ncell);
						}
					}
				}
			}
		}
	}

	// Find the neighbors of each new region.
	for (i = new_regions.Count() - 1; i >= 0; i--) {
		MapRegionClass * region = new_regions[i];
		if (region->Discardable) {
			continue;
		}

		DynamicVectorClass<Cell> * cells = region->Build_Border_Cell_List2();
		bool * adjacent = new bool[MapRegionClass::TotalCount];
		for (j = 0; j < MapRegionClass::TotalCount; j++) {
			adjacent[j] = false;
		}

		for (j = cells->Count() - 1; j >= 0; j--) {
			Cell c = (*cells)[j];
			for (int m = 0; m < FACING_COUNT; m++) {
				Cell ncell = Adjacent_Cell(c, (FacingType)m);
				if (My_In_Radar(ncell)) {
					int id = MapRegionClass::Get_Cell_Data(ncell).RegionID;
					if (id >= 0 && id != region->ID) {
						adjacent[id] = true;
					}
				}
			}
		}

		delete cells;

		MapRegionClass * merge_target = NULL;
		int min_height = -1;
		int max_height = -1;
		int merge_height = -1;
		int max_count = -1;

		for (j = 0; j < MapRegionClass::TotalCount; j++) {
			if (adjacent[j]) {
				MapRegionClass * other = NULL;
				for (int k = 0; k < MapRegionClass::MapRegions.Count(); k++) {
					if (MapRegionClass::MapRegions[k]->ID == j) {
						other = MapRegionClass::MapRegions[k];
						break;
					}
				}

				if (!other->Discardable) {
					if (other->CellCount > max_count && !other->ContainsWater) {
						max_count = other->CellCount;
						merge_height = other->CellHeight;
						merge_target = other;
					}

					if (min_height == -1) {
						min_height = other->CellHeight;
						max_height = other->CellHeight;
					} else {
						if (other->CellHeight > max_height) {
							max_height = other->CellHeight;
						}
						if (other->CellHeight < min_height) {
							min_height = other->CellHeight;
						}
					}
				}
			}
		}

		// Find the heights that differ by one cliff from the neighbors. A cliff has 4 levels.
		DynamicVectorClass<int> heights;
		int diff = max_height - min_height;
		if (diff != 0) {
			if (diff != 4) {
				if (diff == 8) {
					heights.Add((max_height + min_height) / 2);
				}
			} else {
				heights.Add(max_height);
				heights.Add(min_height);
			}
		} else {
			if (min_height >= 4) {
				heights.Add(min_height - 4);
			}
			if (max_height <= 7) {
				heights.Add(max_height + 4);
			}
		}

		delete[] adjacent;

		// Change the height, or merge a small region into its largest neighbor.
		if (region->CellCount > 100) {
			int old_height = region->CellHeight;
			unsigned int max_index = (unsigned int)heights.Count() - 1;
			unsigned int index = Pick_Random_UInt(0, max_index);

			region->CellHeight = heights[index];
			int height_diff = region->CellHeight - old_height;

			Map.Reset_Iterator();
			for (CellClass * cellptr = Map.Iterate(); cellptr; cellptr = Map.Iterate()) {
				Cell c = cellptr->CellID;
				if (MapRegionClass::CellData::Get_Region(c) == region->ID) {
					cellptr->Height += height_diff;
				}
			}
		} else {
			if (merge_target != NULL) {
				int old_height = region->CellHeight;
				region->CellHeight = merge_height;
				int height_diff = region->CellHeight - old_height;

				Map.Reset_Iterator();
				for (CellClass * cellptr = Map.Iterate(); cellptr; cellptr = Map.Iterate()) {
					Cell c = cellptr->CellID;
					if (MapRegionClass::CellData::Get_Region(c) == region->ID) {
						cellptr->Height += height_diff;
					}
				}

				for (int j = region->Cells.Count() - 1; j >= 0; j--) {
					Cell c = region->Cells[j];
					merge_target->Cells.Add(c);
					merge_target->CellCount++;
					MapRegionClass::Get_Cell_Data(c).RegionID = merge_target->ID;
				}

				region->Discardable = true;
			}
		}
	}

	for (i = MapRegionClass::MapRegions.Count() - 1; i >= 0; i--) {
		MapRegionClass * region = MapRegionClass::MapRegions[i];
		if (region != this && region->Discardable) {
			delete region;
		}
	}

	return(true);
}


/// <summary>
/// Only works if Cells is filled. Delete the result.
/// </summary>
DynamicVectorClass<Cell> *MapRegionClass::Build_Border_Cell_List2(void)
{
	DynamicVectorClass<Cell> *cells = new DynamicVectorClass<Cell>;
	cells->Set_Growth_Step(std::max(10, CellCount / 2));

	for (int i = Cells.Count() - 1; i >= 0; i--) {
		Cell cell = Cells[i];
		bool add = false;
		for (int facing = FACING_FIRST; facing < FACING_COUNT; facing++) {
			Cell ncell = Adjacent_Cell(cell, (FacingType)facing);
			if (My_In_Radar(ncell)) {
				if (CellData::Get_Region(ncell) != ID) {
					add = true;
					break;
				}
			}
		}

		if (add) {
			cells->Add(cell);
		}
	}

	return(cells);
}


/// <summary>
/// Returns false if another region is in the way. The cells that were added until then stay in this
/// region.
/// </summary>
bool MapRegionClass::Grow(int rings)
{
	DynamicVectorClass<Cell> * cells = Build_Border_Cell_List();

	for (int i = 0; i < rings; i++) {
		DynamicVectorClass<Cell> * ncells = new DynamicVectorClass<Cell>;
		ncells->Set_Growth_Step(3 * cells->Count());

		for (int j = 0; j < cells->Count(); j++) {
			for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
				Cell ncell = Adjacent_Cell((*cells)[j], dir);
				if (My_In_Radar(ncell)) {
					if (Map[ncell].Height == CellHeight) {
						MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(ncell);
						int id = data.RegionID;
						if (id == -1 && Map[ncell].Is_Tile_Clear()) {
							ncells->Add(ncell);
							data.RegionID = ID;
							Map[ncell].Height = CellHeight;
						} else if (id != ID) {
							delete cells;
							delete ncells;
							return(false);
						}
					}
				}
			}
		}

		delete cells;
		cells = ncells;
	}

	delete cells;
	return(true);
}


bool MapRegionClass::Claim_Expandable_Cells(void)
{
	int i;
	int j;

	DynamicVectorClass<Cell> * cells = Build_Border_Cell_List();

	DynamicVectorClass<Cell> ncells;
	ncells.Set_Growth_Step(50000);

	for (i = 0; i < cells->Count(); i++) {
		ncells.Add((*cells)[i]);
	}

	delete cells;

	while (ncells.Count() > 0) {
		j = ncells.Count() - 1;
		Cell c = ncells[j];
		ncells.Delete_Index(j);
		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
			Cell ncell = Adjacent_Cell(c, dir);
			if (My_In_Radar(ncell)) {
				MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(ncell);
				int id = data.RegionID;
				if (id == -1 && data.CanExpand) {
					data.RegionID = ID;
					ncells.Add(ncell);
				}
			}
		}
	}

	return(true);
}


/// <summary>
/// Splits large land regions into smaller ones at different heights. Despite the name, this isn't
/// used for the ice of the tundra.
/// </summary>
void MapRegionClass::Make_Ice_Regions(void)
{
	int i;
	for (i = 0; i < MapRegionClass::MapRegions.Count(); i++) {
		MapRegionClass::MapRegions[i]->Cells.Clear();
		MapRegionClass::MapRegions[i]->CellCount = 0;
		MapRegionClass::MapRegions[i]->RegionBounds = Rect(9999, 9999, 0, 0);
	}

	// Fill Cells of all regions.
	int grid_size = MapCellStride * MapCellStride;
	for (i = grid_size - 1; i >= 0; i--) {
		CellData & data = MapRegionClass::Get_Cell_Data(i);
		Cell cell = data.CellID;
		int y = cell.Y;
		int x = cell.X;
		if (My_In_Radar(cell)) {
			int id = data.RegionID;
			if (id >= 0 && id < MapRegionClass::MapRegions.Count()) {
				MapRegionClass::MapRegions[id]->CellCount++;
				MapRegionClass::MapRegions[id]->Cells.Add(cell);

				Rect & rect = MapRegionClass::MapRegions[id]->RegionBounds;
				if (!rect.Width) {
					rect.X = x;
					rect.Y = y;
					rect.Width = 1;
					rect.Height = 1;
				}

				int old_x = rect.X;
				if (x >= rect.X + rect.Width) {
					rect.Width = x - old_x + 1;
				}
				if (x < old_x) {
					int old_width = rect.Width;
					rect.X = x;
					rect.Width = old_x - x + old_width;
				}

				int old_y = rect.Y;
				if (y >= rect.Y + rect.Height) {
					rect.Height = y - old_y + 1;
				}
				if (y < old_y) {
					int old_height = rect.Height;
					rect.Y = y;
					rect.Height = old_y - y + old_height;
				}
			}
		}
	}

	// Split the regions until they are small enough.
	double size_limit = ((double)RandomMapGen.SeedData.Cliffs * 0.005 + 0.05) * (double)(int)RandomMapGen.LocalWidth * (double)(int)RandomMapGen.LocalHeight;
	int limit = (int)(size_limit + size_limit);

	while (true) {
		bool restart = false;

		for (int i = 0; i < MapRegionClass::MapRegions.Count(); i++) {
			MapRegionClass * region = MapRegionClass::MapRegions[i];
			if (!region->Unsplittable && !region->ContainsWater) {
				if (region->CellCount > limit) {
					if (region->Split_Region()) {
						delete region;
						restart = true;
						break;
					}
				} else {
					region->Unsplittable = true;
				}
			}
		}

		if (!restart) {
			break;
		}
	}
}


// Unused.
void MapRegionClass::Mark_Interior_Cells(void)
{
	int grid_size = MapCellStride * MapCellStride;
	for (int i = 0; i < grid_size; i++) {
		MapRegionClass::Get_Cell_Data(i).Interior = false;
	}

	Reassign_Border_Cells(8, -2);

	for (int j = 0; j < grid_size; j++) {
		CellData & data = RMGCellData[j];
		if (data.RegionID == ID) {
			RMGCellData[j].Interior = true;
		} else if (data.RegionID == -2) {
			RMGCellData[j].RegionID = ID;
		}
	}
}


bool MapRegionClass::Make_Regions(void)
{
	bool success = RandomMapGen.Expand_All_High_Ground();
	Destroy_Cell_Regions();
	Create_Land_Regions(false);
	if (success) {
		int i;
		for (i = 0; i < MapRegions.Count(); i++) {
			MapRegions[i]->Build_Neighbor_Regions();
		}
		for (i = 0; i < MapRegions.Count(); i++) {
			MapRegions[i]->Make_Region_Connections();
		}
		for (i = 0; i < MapRegions.Count(); i++) {
			delete MapRegions[i]->NeighborRegions;
			MapRegions[i]->NeighborRegions = NULL;
		}
	}
	return(true);
}


void MapRegionClass::Build_Neighbor_Regions(void)
{
	NeighborRegions = new DynamicVectorClass<int>;
	bool * adjacent = new bool[MapRegionClass::TotalCount];
	for (int i = 0; i < MapRegionClass::TotalCount; ++i) {
		adjacent[i] = false;
	}
	DynamicVectorClass<Cell> * cells = Build_Border_Cell_List();

	for (int j = 0; j < cells->Count(); j++) {
		Cell cell = (*cells)[j];
		for (int facing = 0; facing < FACING_COUNT; facing++) {
			Cell ncell = Adjacent_Cell(cell, (FacingType)facing);
			if (My_In_Radar(ncell)) {
				int id = CellData::Get_Region(ncell);
				if (id >= 0) {
					adjacent[id] = true;
				}
			}
		}
	}

	for (int k = 0; k < MapRegionClass::TotalCount; k++) {
		if (adjacent[k] && k != ID) {
			NeighborRegions->Add(k);
		}
	}

	Recount_Cells();

	delete cells;
	delete[] adjacent;
}


bool MapRegionClass::Connect_Regions_With_Bridge(MapRegionClass * region1, MapRegionClass * region2)
{
	int id1 = region1->ID;
	int id2 = region2->ID;

	int tries = 0;
	bool result = false;

	do {
		if (result) {
			break;
		}

		Cell cell = Pick_Random_Cell();

		Rect rect1(cell.X - 1, cell.Y, 3, 1);
		Rect rect2(rect1.X, rect1.Y, 3, 1);
		Rect rect4(cell.X, cell.Y - 1, 1, 3);
		Rect rect3(rect4.X, rect4.Y, 1, 3);

		bool allow_rect3 = true;
		bool allow_rect1 = true;

		// Look for land to the north and south of a random cell. The road on both sides needs 3
		// more cells.
		while (!MapGeneratorClass::Can_Place_Paved_Road(rect1, false, false)) {
			Cell cell1;
			Cell cell2;
			cell1.X = rect1.X;
			cell2.X = rect1.X + 2;
			rect1.Y--;
			cell1.Y = rect1.Y;
			cell2.Y = rect1.Y;
			CellClass * cptr1 = &Map[cell1];
			CellClass * cptr2 = &Map[cell2];
			if (!Map.In_Local_Radar(cell1) || !Map.In_Local_Radar(cell2) || cptr1->Is_Tile_Cliff() || cptr2->Is_Tile_Cliff()) {
				allow_rect1 = false;
				break;
			}
		}

		if (allow_rect1) {
			if (MapGeneratorClass::Can_Place_Paved_Road(Rect(rect1.X, rect1.Y - 3, 3, 3), false, false)) {
				while (!MapGeneratorClass::Can_Place_Paved_Road(rect2, false, false)) {
					Cell cell1;
					Cell cell2;
					cell1.X = rect2.X;
					cell2.X = rect2.X + 2;
					rect2.Y++;
					cell1.Y = rect2.Y;
					cell2.Y = rect2.Y;
					CellClass * cptr1 = &Map[cell1];
					CellClass * cptr2 = &Map[cell2];
					if (!Map.In_Local_Radar(cell1) || !Map.In_Local_Radar(cell2) || cptr1->Is_Tile_Cliff() || cptr2->Is_Tile_Cliff()) {
						allow_rect1 = false;
						break;
					}
				}

				if (allow_rect1) {
					if (!MapGeneratorClass::Can_Place_Paved_Road(Rect(rect2.X, rect2.Y + 1, 3, 3), false, false)) {
						allow_rect1 = false;
					}
				}
			} else {
				allow_rect1 = false;
			}
		}

		// Do the same to the west and east.
		while (!MapGeneratorClass::Can_Place_Paved_Road(rect3, false, false)) {
			Cell cell1;
			Cell cell2;
			cell1.Y = rect3.Y;
			cell2.Y = rect3.Y + 2;
			rect3.X--;
			cell1.X = rect3.X;
			cell2.X = rect3.X;
			CellClass * cptr1 = &Map[cell1];
			CellClass * cptr2 = &Map[cell2];
			if (!Map.In_Local_Radar(cell1) || !Map.In_Local_Radar(cell2) || cptr1->Is_Tile_Cliff() || cptr2->Is_Tile_Cliff()) {
				allow_rect3 = false;
				break;
			}
		}

		if (allow_rect3) {
			if (MapGeneratorClass::Can_Place_Paved_Road(Rect(rect3.X - 3, rect3.Y, 3, 3), false, false)) {
				while (!MapGeneratorClass::Can_Place_Paved_Road(rect4, false, false)) {
					Cell cell1;
					Cell cell2;
					cell1.Y = rect4.Y;
					cell2.Y = rect4.Y + 2;
					rect4.X++;
					cell1.X = rect4.X;
					cell2.X = rect4.X;
					CellClass * cptr1 = &Map[cell1];
					CellClass * cptr2 = &Map[cell2];
					if (!Map.In_Local_Radar(cell1) || !Map.In_Local_Radar(cell2) || cptr1->Is_Tile_Cliff() || cptr2->Is_Tile_Cliff()) {
						allow_rect3 = false;
						break;
					}
				}

				if (allow_rect3) {
					if (!MapGeneratorClass::Can_Place_Paved_Road(Rect(rect4.X + 1, rect4.Y, 3, 3), false, false)) {
						allow_rect3 = false;
					}
				}
			} else {
				allow_rect3 = false;
			}
		}

		// Check which regions were found. If both directions are possible, use the shorter one.
		int len1 = 999;
		int len2 = 999;
		int region_a = -1;
		int region_b = -1;
		int region_c = -1;
		int region_d = -1;

		if (allow_rect1) {
			len1 = abs(rect2.Y - rect1.Y);
			if (RMGCellData != NULL) {
				region_a = MapRegionClass::Get_Cell_Data(Cell(rect1.X, rect1.Y)).RegionID;
				region_b = MapRegionClass::Get_Cell_Data(Cell(rect2.X, rect2.Y)).RegionID;
			} else {
				region_a = -1;
				region_b = -1;
			}
		}

		if (allow_rect3) {
			len2 = abs(rect4.X - rect3.X);
			if (RMGCellData == NULL) {
				region_c = -1;
				region_d = -1;
			} else {
				region_c = MapRegionClass::Get_Cell_Data(Cell(rect4.X, rect4.Y)).RegionID;
				region_d = MapRegionClass::Get_Cell_Data(Cell(rect3.X, rect3.Y)).RegionID;
			}
		}

		if (allow_rect1) {
			if ((region_a != id1 || region_b != id2) && (region_a != id2 || region_b != id1)) {
				allow_rect1 = false;
			}
		}

		if (allow_rect3) {
			if (region_c == id1 && region_d == id2 || region_c == id2 && region_d == id1) {
				if (allow_rect1) {
					if (len1 < len2) {
						allow_rect3 = false;
					} else {
						allow_rect1 = false;
					}
				}
			} else {
				allow_rect3 = false;
			}
		}

		// The more often this failed, the longer the bridge can be.
		Rect bridge(0, 0, 0, 0);
		int max_len = tries / 25 + 8;

		if (allow_rect3 && len2 < max_len) {
			bridge = Rect(rect3.X, rect3.Y, rect4.X - rect3.X + 1, 3);
		} else if (allow_rect1 && len1 < max_len) {
			bridge = Rect(rect1.X, rect1.Y, 3, rect2.Y - rect1.Y + 1);
		}

		if (bridge.Is_Valid()) {
			if (allow_rect3) {
				if (Is_Bridge_Allowed(bridge)) {
					// Place a bridge from west to east, with a road at each end.
					for (int y = bridge.Y; y < bridge.Y + bridge.Height; y++) {
						for (int x = bridge.X; x < bridge.X + bridge.Width; x++) {
							if (x == bridge.X) {
								Map[Cell(x, y)].Overlay = OVERLAY_LOWBRIDGE_21;
							} else if (x == bridge.X + bridge.Width - 1) {
								Map[Cell(x, y)].Overlay = OVERLAY_LOWBRIDGE_19;
							} else {
								Map[Cell(x, y)].Overlay = (OverlayType)(OVERLAY_LOWBRIDGE_01 + (x % 4));
							}
							Map[Cell(x, y)].OverlayData = y - bridge.Y;
						}
					}

					if (MapGeneratorClass::Can_Place_Paved_Road_End(Rect(bridge.X + bridge.Width, bridge.Y - 2, 6, 6), false) && Pick_Random_UInt(0, 1)) {
						MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 10), Cell(bridge.X + bridge.Width, bridge.Y));
					} else {
						MapGeneratorClass::Place_Tile(IsometricTileTypeClass::PavedRoadEnds, Cell(bridge.X + bridge.Width, bridge.Y));
					}

					if (MapGeneratorClass::Can_Place_Paved_Road_End(Rect(bridge.X - 6, bridge.Y - 2, 6, 6), false) && Pick_Random_UInt(0, 1)) {
						MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 9), Cell(bridge.X - 4, bridge.Y));
					} else {
						MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoadEnds + 2), Cell(bridge.X - 1, bridge.Y));
					}

					if (!Place_Bridge_Hut(Rect(bridge.X, bridge.Y - 1, 2, 5))) {
						Place_Bridge_Hut(Rect(bridge.X - 1, bridge.Y - 2, 3, 7));
					}

					if (!Place_Bridge_Hut(Rect(bridge.X + bridge.Width - 2, bridge.Y - 1, 2, 5))) {
						Place_Bridge_Hut(Rect(bridge.X + bridge.Width - 2, bridge.Y - 2, 3, 7));
					}

					result = true;
				}
			} else if (bridge.Height > 0 && allow_rect1 && Is_Bridge_Allowed(bridge)) {
				// Do the same for a bridge from north to south.
				for (int y = bridge.Y; y < bridge.Y + bridge.Height; y++) {
					for (int x = bridge.X; x < bridge.X + bridge.Width; x++) {
						if (y == bridge.Y) {
							Map[Cell(x, y)].Overlay = OVERLAY_LOWBRIDGE_23;
						} else if (y == bridge.Y + bridge.Height - 1) {
							Map[Cell(x, y)].Overlay = OVERLAY_LOWBRIDGE_25;
						} else {
							Map[Cell(x, y)].Overlay = (OverlayType)(OVERLAY_LOWBRIDGE_10 + (y % 4));
						}
						Map[Cell(x, y)].OverlayData = x - bridge.X;
					}
				}

				if (MapGeneratorClass::Can_Place_Paved_Road_End(Rect(bridge.X - 2, bridge.Y - 6, 7, 6), false) && Pick_Random_UInt(0, 1)) {
					MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 13), Cell(bridge.X, bridge.Y - 4));
				} else {
					MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoadEnds + 1), Cell(bridge.X, bridge.Y - 1));
				}

				if (MapGeneratorClass::Can_Place_Paved_Road_End(Rect(bridge.X - 2, bridge.Y + bridge.Height, 7, 6), false) && Pick_Random_UInt(0, 1)) {
					MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 12), Cell(bridge.X, bridge.Y + bridge.Height));
				} else {
					MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoadEnds + 3), Cell(bridge.X, bridge.Y + bridge.Height));
				}

				if (!Place_Bridge_Hut(Rect(bridge.X - 1, bridge.Y, 5, 2))) {
					Place_Bridge_Hut(Rect(bridge.X - 2, bridge.Y - 1, 7, 3));
				}

				if (!Place_Bridge_Hut(Rect(bridge.X - 1, bridge.Y + bridge.Height - 2, 5, 2))) {
					Place_Bridge_Hut(Rect(bridge.X - 2, bridge.Y + bridge.Height - 2, 7, 3));
				}

				result = true;
			}
		}

	} while (++tries < 200);

	return(result);
}


bool MapRegionClass::Is_Bridge_Allowed(Rect const & rect) const
{
	int height = Map[Cell(rect.X, rect.Y)].Height;

	if (My_In_Radar(Cell(rect.X, rect.Y)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1, rect.Y)) &&
		My_In_Radar(Cell(rect.X, rect.Y + rect.Height - 1)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1,rect.Y + rect.Height - 1))) {
		for (int y = rect.Y; y < rect.Y + rect.Height + 1; y++) {
			for (int x = rect.X; x < rect.X + rect.Width + 1; x++) {
				CellClass *cptr = &Map[Cell(x,y)];
				if (cptr->Overlay != OVERLAY_NONE) {
					return(false);
				}
				if (cptr->Height != height) {
					return(false);
				}
				if (!cptr->Is_Tile_Clear() && !cptr->Is_Tile_With_Water()) {
					return(false);
				}
			}
		}
		return(true);
	}
	return(false);
}


bool MapRegionClass::Place_Bridge_Hut(Rect const & rect) const
{
	for (int y = rect.Y; y < rect.Y + rect.Height + 1; y++) {
		for (int x = rect.X; x < rect.X + rect.Width + 1; x++) {
			CellClass *cptr = &Map[Cell(x,y)];
			if (cptr->Overlay == OVERLAY_NONE && cptr->Is_Tile_Clear() && cptr->Cell_Occupier() == NULL) {
				HouseClass *hptr = House_From_HousesType(HouseTypeClass::From_Name("Neutral"));
				StructType caba = BuildingTypeClass::From_Name("CABHUT");
				BuildingClass *thehut = new BuildingClass(BuildingTypes[caba], hptr);
				thehut->Unlimbo(cptr->CellID);
				return(true);
			}
		}
	}
	return(false);
}


void MapRegionClass::Make_Region_Connections(void)
{
	if (ContainsWater) {
		for (int i = 0; i < NeighborRegions->Count() - 1; i++) {
			MapRegionClass * region = From_ID((*NeighborRegions)[i]);
			if (region->NeighborRegions->Count() > 1 || region->CellCount > 50) {
				for (int k = i + 1; k < NeighborRegions->Count(); k++) {
					MapRegionClass * region2 = From_ID((*NeighborRegions)[k]);
					if ((region2->NeighborRegions->Count() > 1 || region2->CellCount > 50) && !region2->ContainsWater) {
						if (region2->CellHeight == region->CellHeight && region->CellHeight == CellHeight) {
							Connect_Regions_With_Bridge(region, region2);
						}
					}
				}
			}
		}
	} else {
		for (int i = 0; i < NeighborRegions->Count(); i++) {
			MapRegionClass * region = From_ID((*NeighborRegions)[i]);
			if (region->ID > ID && region->CellHeight != CellHeight) {
				int total = 0;
				int target = ((int)Pick_Random_UInt(0, 100) < RandomMapGen.SeedData.Accessibility ? Pick_Random_UInt(1, 2) : 0) + 1;

				int tries = 0;

				// id1 is the higher region. The ramps are built from there.
				int id1 = region->CellHeight > CellHeight ? region->ID : ID;
				int id2 = region->CellHeight > CellHeight ? ID : region->ID;

				MapRegionClass * region2 = From_ID(id1);
				DynamicVectorClass<Cell> * cells = region2->Build_Border_Cell_List();

				while (total < target && tries < 100) {
					Cell cell = (*cells)[Pick_Random_UInt(0, cells->Count() - 1)];
					if (Map.In_Local_Radar(cell)) {
						total += region2->Connect_Regions_With_Ramp(cell, id2, (tries > 50)) ? 1 : 0;
					}
					tries++;
				}
				if (total == 0) {
					HasConnections = false;
				}

				delete cells;
			}
		}
	}
}


/// <summary>
/// Call this for the higher region, with a cell at its border.
/// </summary>
/// <param name="allow_fallback">If no ramp fits the border, try a straight ramp in any
/// direction.</param>
bool MapRegionClass::Connect_Regions_With_Ramp(Cell const & cell, int region_id, bool allow_fallback)
{
	bool valid = true;
	unsigned mask = Build_Neighbor_Region_Mask(cell, valid, region_id);
	if (!valid) {
		return(false);
	}

	bool result = false;

	if (mask == (MG_FACINGF_N | MG_FACINGF_NE | MG_FACINGF_E | MG_FACINGF_SE | MG_FACINGF_S | MG_FACINGF_SW | MG_FACINGF_W | MG_FACINGF_NW)) {
		return(false);
	}

	{
		Cell c1;
		Cell c2;

		// Try the corners first.
		if ((mask & (MG_FACINGF_N | MG_FACINGF_E)) == (MG_FACINGF_N | MG_FACINGF_E)
			&& (mask & (MG_FACINGF_S | MG_FACINGF_SW | MG_FACINGF_W)) == 0) {
			c1.X = cell.X - 1;
			c1.Y = cell.Y - 5;
			c2.X = cell.X + 5;
			c2.Y = cell.Y + 1;
			if ((mask & MG_FACINGF_NW) != 0) {
				++c1.Y;
			}
			if ((mask & MG_FACINGF_SE) != 0) {
				--c2.X;
			}
			result = Build_Corner_Ramp_SW(c1, c2, region_id);
		}

		if (!result && (mask & (MG_FACINGF_E | MG_FACINGF_S)) == (MG_FACINGF_E | MG_FACINGF_S)
			&& (mask & (MG_FACINGF_NE | MG_FACINGF_SW)) == 0) {
			c1.X = cell.X + 5;
			c1.Y = cell.Y - 1;
			c2.X = cell.X - 1;
			c2.Y = cell.Y + 5;
			if ((mask & MG_FACINGF_SW) != 0) {
				--c2.Y;
			}
			if ((mask & MG_FACINGF_NE) != 0) {
				--c1.X;
			}
			result = Build_Corner_Ramp_NW(c1, c2, region_id);
		}

		if (!result && (mask & (MG_FACINGF_S | MG_FACINGF_W)) == (MG_FACINGF_S | MG_FACINGF_W)
			&& (mask & (MG_FACINGF_N | MG_FACINGF_NE | MG_FACINGF_E)) == 0) {
			c1.X = cell.X + 1;
			c1.Y = cell.Y + 5;
			c2.X = cell.X - 5;
			c2.Y = cell.Y - 1;
			if ((mask & MG_FACINGF_NW) != 0) {
				--c2.X;
			}
			if ((mask & MG_FACINGF_SE) != 0) {
				--c1.Y;
			}
			result = Build_Corner_Ramp_NE(c1, c2, region_id);
		}

		if (!result && (mask & (MG_FACINGF_N | MG_FACINGF_W)) == (MG_FACINGF_N | MG_FACINGF_W)
			&& (mask & (MG_FACINGF_E | MG_FACINGF_SE | MG_FACINGF_S)) == 0) {
			c1.X = cell.X - 5;
			c1.Y = cell.Y + 1;
			c2.X = cell.X + 1;
			c2.Y = cell.Y - 5;
			if ((mask & MG_FACINGF_NE) != 0) {
				++c2.Y;
			}
			if ((mask & MG_FACINGF_SW) != 0) {
				++c1.X;
			}
			result = Build_Corner_Ramp_NE(c1, c2, region_id);
		}

		// Then try the straight ramps.
		if (!result && (mask & (MG_FACINGF_SW | MG_FACINGF_W | MG_FACINGF_NW)) == 0
			&& (mask & (MG_FACINGF_N | MG_FACINGF_S)) != 0) {
			c1.X = cell.X - 1;
			c1.Y = cell.Y - 4;
			c2.X = c1.X;
			c2.Y = cell.Y + 4;
			if ((mask & MG_FACINGF_N) != 0) {
				++c1.Y;
				++c2.Y;
			}
			if ((mask & MG_FACINGF_S) != 0) {
				--c2.Y;
				--c1.Y;
			}

			c1.X += Pick_Random_UInt(0, 1);
			c2.X += Pick_Random_UInt(0, 1);

			result = Build_West_Ramp(c1, c2, region_id);
		}

		if (!result && (mask & (MG_FACINGF_NE | MG_FACINGF_E | MG_FACINGF_SE)) == 0
			&& (mask & (MG_FACINGF_N | MG_FACINGF_S)) != 0) {
			c1.X = cell.X + 1;
			c1.Y = cell.Y + 4;
			c2.X = c1.X;
			c2.Y = cell.Y - 4;
			if ((mask & MG_FACINGF_N) != 0) {
				++c2.Y;
				++c1.Y;
			}
			if ((mask & MG_FACINGF_S) != 0) {
				--c1.Y;
				--c2.Y;
			}

			c1.X += Pick_Random_UInt(0, 1) - 1;
			c2.X += Pick_Random_UInt(0, 1) - 1;

			result = Build_East_Ramp(c1, c2, region_id);
		}

		if (!result && (mask & (MG_FACINGF_N | MG_FACINGF_NE | MG_FACINGF_NW)) == 0
			&& (mask & (MG_FACINGF_E | MG_FACINGF_W)) != 0) {
			c1.X = cell.X + 4;
			c1.Y = cell.Y - 1;
			c2.X = cell.X - 4;
			c2.Y = c1.Y;
			if ((mask & MG_FACINGF_W) != 0) {
				++c2.X;
				++c1.X;
			}
			if ((mask & MG_FACINGF_E) != 0) {
				--c1.X;
				--c2.X;
			}

			c1.Y += Pick_Random_UInt(0, 1);
			c2.Y += Pick_Random_UInt(0, 1);

			result = Build_North_Ramp(c1, c2, region_id);
		}

		if (!result && (mask & (MG_FACINGF_SE | MG_FACINGF_S | MG_FACINGF_SW)) == 0
			&& (mask & (MG_FACINGF_E | MG_FACINGF_W)) != 0) {
			c1.X = cell.X - 4;
			c1.Y = cell.Y + 1;
			c2.X = cell.X + 4;
			c2.Y = c1.Y;
			if ((mask & MG_FACINGF_W) != 0) {
				++c1.X;
				++c2.X;
			}
			if ((mask & MG_FACINGF_E) != 0) {
				--c2.X;
				--c1.X;
			}

			c1.Y += Pick_Random_UInt(0, 1) - 1;
			c2.Y += Pick_Random_UInt(0, 1) - 1;

			result = Build_South_Ramp(c1, c2, region_id);
		}

		if (allow_fallback) {
			if (!result) {

				if ((mask & MG_FACINGF_S) == 0) {
					result = Build_South_Ramp(Cell(cell.X - 4, cell.Y + 1), Cell(cell.X + 4, cell.Y + 1), region_id);
				}

				if (!result && (mask & MG_FACINGF_E) == 0) {
					result = Build_East_Ramp(Cell(cell.X + 1, cell.Y + 4), Cell(cell.X + 1, cell.Y - 4), region_id);
				}

				if (!result && (mask & MG_FACINGF_S) == 0) {
					result = Build_North_Ramp(Cell(cell.X + 4, cell.Y - 1), Cell(cell.X - 4, cell.Y - 1), region_id);
				}

				if (!result && (mask & MG_FACINGF_W) == 0) {
					return(Build_West_Ramp(Cell(cell.X - 1, cell.Y - 4), Cell(cell.X - 1, cell.Y + 4), region_id));
				}
			}
		}
	}

	return(result);
}


// Sets a bit if at least 6 cells of the 5x5 block in that direction are in this region.
unsigned MapRegionClass::Build_Neighbor_Region_Mask(Cell const & cell, bool & valid, int unknown)
{
	Cell c = (cell - Cell(2, 2));
	int ox = c.X;
	int oy = c.Y;

	if (!MapGeneratorClass::Region_Cell_Count_At_Least(Rect(ox, oy, 5, 5), ID, unknown, 6)) {
		valid = false;
		return(0);
	}

	unsigned mask = 0;
	for (int y = 0; y < 3; y++) {
		for (int x = 0; x < 3; x++) {
			if (y != 1 || x != 1) {
				if (MapGeneratorClass::Region_Cell_Count_At_Least(Rect(ox + 5 * (x - 1), oy + 5 * (y - 1), 5, 5), ID, unknown, 6)) {
					static int _facing_bits[3][3] = {
						MG_FACINGF_NW, MG_FACINGF_N, MG_FACINGF_NE,
						MG_FACINGF_W, 0, MG_FACINGF_E,
						MG_FACINGF_SW, MG_FACINGF_S, MG_FACINGF_SE
					};
					mask |= _facing_bits[y][x];
				}
			}
		}
	}

	return(mask);
}


// The straight ramps lead down from this region to region_id. cell1 and cell2 are the two ends of
// the ramp. If one of them is farther forward, a part of the ramp is diagonal.
bool MapRegionClass::Build_South_Ramp(Cell const & cell1, Cell const & cell2, int region_id)
{
	Rect rect(cell1.X - 5, std::min(cell1.Y, cell2.Y) - 3, cell2.X - cell1.X + 9, std::max(cell1.Y, cell2.Y) - std::min(cell1.Y, cell2.Y) + 11);
	if (!Is_Ramp_Area_Clear(rect, region_id)) {
		return(false);
	}

	int dy = cell2.Y - cell1.Y;
	int abs_dy = abs(dy);
	int dx = cell2.X - cell1.X;
	if (abs_dy > dx - 5) {
		return(false);
	}

	int half = (dx + 1) / 2 + 3;

	// Prepare the ground: region_id at the bottom of the ramp, this region at the top.
	Flatten_Area(Rect(rect.X, cell1.Y + 1, half + 2, rect.Height - cell1.Y + rect.Y + 1), region_id);
	Flatten_Area(Rect(cell2.X - (dx + 1) / 2, cell2.Y + 1, half + 2, rect.Height - cell2.Y + rect.Y + 1), region_id);
	Flatten_Area(Rect(rect.X + 4, rect.Y + 2, half - 2, cell1.Y - rect.Y - 1));
	Flatten_Area(Rect(cell2.X - half + 2, rect.Y + 2, half - 1, cell2.Y - rect.Y - 1));

	MapGeneratorClass::Place_Tile(IsometricTileTypeClass::SlopeSetPieces, cell1, region_id, CellHeight);
	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 1), cell2 - Cell(2, 0), region_id, CellHeight);

	Cell cell;
	Cell tail(0, 0);

	// Place the diagonal part next to cell1 or next to cell2.
	if (dy != 0) {
		int rsel = Pick_Random_UInt(0, 1);

		Cell bias;
		bias.X = 0;
		int down = dy > 0;
		bias.Y = (dy >= 0) - 1;

		if (rsel == 1) {
			tail.X = abs_dy;
			tail.Y = dy;
		} else {
			bias.X = cell2.X - abs_dy - cell1.X - 5;
		}

		int forward = 0;
		if (abs_dy > 0) {
			int backward = 0;
			do {
				static int _heights[] = {3, 2, 1, 0, 0};
				// RampType, from the top to the bottom of the ramp. The first 5 are for dy < 0.
				static int _ramps[] = {11, 15, 15, 15, 7, 12, 16, 16, 16, 8};

				for (int row = 0; row < 5; row++) {
					int add_y = down ? forward : backward;

					Cell pos = Cell(cell1.X + 3, cell1.Y) + Cell(forward, row) + bias;
					cell = Cell(pos.X, pos.Y + add_y);

					CellClass * cellptr = &Map[cell];

					unsigned char height = (unsigned char)_heights[row];
					cellptr->Height = CellHeight + height - 4;

					unsigned char ramp = (unsigned char)_ramps[5 * down + row];
					cellptr->Ramp = ramp;
					cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + ramp - 1);
					cellptr->SubTile = 0;
				}

				forward++;
				backward--;
			} while (forward < abs_dy);
		}
	}

	// Place the straight part.
	for (int x = 0; x < cell2.X - cell1.X - abs_dy - 5; x++) {
		for (int i = 0; i < 4; i++) {
			cell = Cell(cell1.X + 3, cell1.Y) + Cell(x, i) + tail;
			CellData::Set_Region(cell, region_id);
			CellClass * cellptr = &Map[cell];
			cellptr->Height = CellHeight - i - 1;
			cellptr->Ramp = 4;
			cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 3);
			cellptr->SubTile = 0;
		}
	}

	return(true);
}


bool MapRegionClass::Build_East_Ramp(Cell const & cell1, Cell const & cell2, int region_id)
{
	int x_max = std::max(cell1.X, cell2.X);
	int x_min = std::min(cell1.X, cell2.X);

	Rect rect;
	rect.X      = x_min - 3;
	rect.Y      = cell2.Y - 4;
	rect.Height = cell1.Y - cell2.Y + 9;
	rect.Width  = x_max - x_min + 11;

	if (!Is_Ramp_Area_Clear(rect, region_id)) {
		return(false);
	}

	int dx = cell2.X - cell1.X;
	int dy = cell1.Y - cell2.Y;
	int abs_dx = abs(dx);
	if (abs_dx > dy - 5) {
		return(false);
	}

	int half = (dy + 1) / 2 + 2;

	Flatten_Area(Rect(cell1.X + 1, cell1.Y - (dy + 1) / 2, 7, half + 3), region_id);
	Flatten_Area(Rect(cell2.X + 1, rect.Y, 7, half + 2), region_id);
	Flatten_Area(Rect(rect.X + 2, cell1.Y - (dy + 1) / 2, cell1.X - rect.X - 1, (dy + 1) / 2 + 1));
	Flatten_Area(Rect(rect.X + 2, cell2.Y, cell2.X - rect.X - 1, (dy + 1) / 2));

	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 2), cell1 - Cell(0, 2), region_id, CellHeight);
	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 3), cell2, region_id, CellHeight);

	Cell cell;
	Cell tail(0, 0);

	if (dx != 0) {
		int rsel = Pick_Random_UInt(0, 1);

		int right = dx > 0;
		Cell bias((dx >= 0) - 1, 0);

		if (rsel == 1) {
			tail.X = dx;
			tail.Y = -abs_dx;
		} else {
			bias = Cell((dx >= 0) - 1, -(short)(cell1.Y - abs_dx - cell2.Y - 5));
		}

		int forward = 0;
		if (abs_dx > 0) {
			int backward = 0;
			do {
				static int _heights[] = {3, 2, 1, 0, 0};
				static int _ramps[] = {10, 14, 14, 14, 6, 11, 15, 15, 15, 7};

				for (int row = 0; row < 5; row++) {
					int add_x = right ? forward : backward;

					Cell pos = Cell(cell1.X, cell1.Y - 3) + Cell(row, -forward) + bias;
					cell = Cell(pos.X + add_x, pos.Y);

					CellClass * cellptr = &Map[cell];

					unsigned char height = (unsigned char)_heights[row];
					cellptr->Height = CellHeight + height - 4;

					unsigned char ramp = (unsigned char)_ramps[5 * right + row];
					cellptr->Ramp = ramp;
					cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + ramp - 1);
					cellptr->SubTile = 0;
				}

				forward++;
				backward--;
			} while (forward < abs_dx);
		}
	}

	for (int y = 0; y < cell1.Y - cell2.Y - abs_dx - 5; y++) {
		for (int i = 0; i < 4; i++) {
			cell = Cell(cell1.X, cell1.Y - 3) + Cell(i, -y) + tail;
			CellData::Set_Region(cell, region_id);
			CellClass * cellptr = &Map[cell];
			cellptr->Height = CellHeight - i - 1;
			cellptr->Ramp = 3;
			cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 2);
			cellptr->SubTile = 0;
		}
	}

	return(true);
}


bool MapRegionClass::Build_North_Ramp(Cell const & cell1, Cell const & cell2, int region_id)
{
	Rect rect(cell2.X - 4, std::min(cell1.Y, cell2.Y) - 7, cell1.X - cell2.X + 8, std::max(cell1.Y, cell2.Y) - std::min(cell1.Y, cell2.Y) + 11);
	if (!Is_Ramp_Area_Clear(rect, region_id)) {
		return(false);
	}

	int dy = cell2.Y - cell1.Y;
	int dx = cell1.X - cell2.X;
	int abs_dy = abs(dy);
	if (abs_dy > dx - 5) {
		return(false);
	}

	int half = (dx + 1) / 2 + 3;

	Flatten_Area(Rect(rect.X, rect.Y, half + 2, cell2.Y - rect.Y), region_id);
	Flatten_Area(Rect(cell1.X - half + 2, rect.Y, half + 3, cell1.Y - rect.Y), region_id);
	Flatten_Area(Rect(cell2.X, cell2.Y, half - 2, rect.Height + rect.Y - cell2.Y - 2));
	Flatten_Area(Rect(cell1.X - half + 2, cell1.Y, half - 1, rect.Height + rect.Y - cell1.Y - 2));

	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 4), cell2 - Cell(0, 3), region_id, CellHeight);
	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 5), cell1 - Cell(2, 3), region_id, CellHeight);
	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 6), cell1 - Cell(1, 1), region_id, CellHeight);

	Cell cell;
	Cell tail(0, 0);

	if (dy != 0) {
		int rsel = Pick_Random_UInt(0, 1);

		Cell bias;
		bias.X = 0;
		int down = dy > 0;
		bias.Y = dy < 0;

		if (rsel == 1) {
			tail.X = abs_dy;
			tail.Y = -dy;
		} else {
			bias.X = cell1.X - abs_dy - cell2.X - 5;
		}

		int forward = 0;
		if (abs_dy > 0) {
			int backward = 0;
			do {
				static int _heights[] = {3, 2, 1, 0, 0};
				static int _ramps[] = {10, 14, 14, 14, 6, 9, 13, 13, 13, 5};

				for (int row = 0; row < 5; row++) {
					int add_y = down ? backward : forward;

					Cell pos = Cell(cell2.X + 3, cell2.Y) + Cell(forward, -row) + bias;
					cell = Cell(pos.X, pos.Y + add_y);

					CellClass * cellptr = &Map[cell];

					unsigned char height = (unsigned char)_heights[row];
					cellptr->Height = CellHeight + height - 4;

					unsigned char ramp = (unsigned char)_ramps[5 * down + row];
					cellptr->Ramp = ramp;
					cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + ramp - 1);
					cellptr->SubTile = 0;
				}

				forward++;
				backward--;
			} while (forward < abs_dy);
		}
	}

	for (int x = 0; x < cell1.X - cell2.X - abs_dy - 5; x++) {
		for (int i = 0; i < 4; i++) {
			cell = Cell(cell2.X + 3, cell2.Y) + Cell(x, -i) + tail;
			CellData::Set_Region(cell, region_id);
			CellClass * cellptr = &Map[cell];
			cellptr->Height = CellHeight - i - 1;
			cellptr->Ramp = 2;
			cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 1);
			cellptr->SubTile = 0;
		}
	}

	return(true);
}


bool MapRegionClass::Build_West_Ramp(Cell const & cell1, Cell const & cell2, int region_id)
{
	int x_max = std::max(cell1.X, cell2.X);
	int x_min = std::min(cell1.X, cell2.X);

	Rect rect;
	rect.X      = x_min - 7;
	rect.Y      = cell1.Y - 4;
	rect.Height = cell2.Y - cell1.Y + 9;
	rect.Width  = x_max - x_min + 11;

	if (!Is_Ramp_Area_Clear(rect, region_id)) {
		return(false);
	}

	int dx = cell2.X - cell1.X;
	int dy = cell2.Y - cell1.Y;
	int abs_dx = abs(dx);
	if (abs_dx > dy - 5) {
		return(false);
	}

	int half = (dy + 1) / 2 + 2;

	Flatten_Area(Rect(rect.X, rect.Y, cell1.X - rect.X, half + 2), region_id);
	Flatten_Area(Rect(rect.X, cell2.Y - half + 3, cell2.X - rect.X, half + 2), region_id);
	Flatten_Area(Rect(cell1.X, cell1.Y, rect.X + rect.Width - cell1.X - 1, half - 1));
	Flatten_Area(Rect(cell2.X, cell2.Y - half + 3, rect.X + rect.Width - cell2.X - 1, half - 2));

	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 7), cell1 - Cell(3, 0), region_id, CellHeight);
	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 8), cell2 - Cell(3, 2), region_id, CellHeight);
	MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 9), cell2 - Cell(1, 1), region_id, CellHeight);

	Cell cell;
	Cell tail(0, 0);

	if (dx != 0) {
		int rsel = Pick_Random_UInt(0, 1);

		int right = dx > 0;
		Cell bias(dx > 0, 0);

		if (rsel == 1) {
			tail.X = dx;
			tail.Y = abs_dx;
		} else {
			bias.Y = cell2.Y - abs_dx - cell1.Y - 5;
		}

		int forward = 0;
		if (abs_dx > 0) {
			int backward = 0;
			do {
				static int _heights[] = {3, 2, 1, 0, 0};
				static int _ramps[] = {9, 13, 13, 13, 5, 12, 16, 16, 16, 8};

				for (int row = 0; row < 5; row++) {
					int add_x = right ? forward : backward;

					Cell pos = Cell(cell1.X, cell1.Y + 3) + Cell(-row, forward) + bias;
					cell = Cell(pos.X + add_x, pos.Y);

					CellClass * cellptr = &Map[cell];

					unsigned char height = (unsigned char)_heights[row];
					cellptr->Height = CellHeight + height - 4;

					unsigned char ramp = (unsigned char)_ramps[5 * right + row];
					cellptr->Ramp = ramp;
					cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + ramp - 1);
					cellptr->SubTile = 0;
				}

				forward++;
				backward--;
			} while (forward < abs_dx);
		}
	}

	for (int y = 0; y < cell2.Y - cell1.Y - abs_dx - 5; y++) {
		for (int i = 0; i < 4; i++) {
			cell = Cell(cell1.X, cell1.Y + 3) + Cell(-i, y) + tail;
			CellData::Set_Region(cell, region_id);
			CellClass * cellptr = &Map[cell];
			cellptr->Height = CellHeight - i - 1;
			cellptr->Ramp = 1;
			cellptr->ITType = IsometricTileTypeClass::RampStart;
			cellptr->SubTile = 0;
		}
	}

	return(true);
}


// The corner ramps lead down around a corner of this region.
bool MapRegionClass::Build_Corner_Ramp_SE(Cell const & cell1, Cell const & cell2, int region_id)
{
	int dx = cell2.X - cell1.X;
	if (dx >= 3) {
		int dy = cell1.Y - cell2.Y;
		if (dy >= 3) {
			Rect rect(cell1.X - 2, cell2.Y - 2, dx + 10, dy + 10);
			if (Is_Ramp_Area_Clear(rect, region_id)) {

				Flatten_Area(Rect(rect.X, cell1.Y + 1, rect.Width, 7), region_id);
				Flatten_Area(Rect(cell2.X + 1, rect.Y, 7, rect.Height), region_id);
				Flatten_Area(Rect(cell1.X, cell1.Y - 1, 1, 2));
				Flatten_Area(Rect(cell2.X - 1, cell2.X, 2, 1));
				Flatten_Area(Rect(cell1.X + 1, cell2.Y + 1, cell2.X - cell1.X - 1, cell1.Y - cell2.Y - 1));

				MapGeneratorClass::Place_Tile(IsometricTileTypeClass::SlopeSetPieces, cell1, region_id, CellHeight);
				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 3), cell2, region_id, CellHeight);

				for (int i = 0; i < 4; ++i) {
					CellClass * cptr = &Map[Cell(cell2.X + i, cell1.Y + i)];
					cptr->Height = CellHeight - (char)i - 1;
					cptr->Ramp = 7;
					cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 6);
					cptr->SubTile = 0;
				}

				for (int j = 0; j < 4; ++j) {
					for (int k = 0; k < cell2.X - cell1.X + j - 3; ++k) {
						CellClass * cptr = &Map[Cell(cell1.X + k + 3, cell1.Y + j)];
						cptr->Height = CellHeight - (char)j - 1;
						cptr->Ramp = 4;
						cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 3);
						cptr->SubTile = 0;
					}
				}

				for (int m = 0; m < 4; ++m) {
					for (int n = 0; n < cell1.Y - cell2.Y + m - 3; ++n) {
						CellClass * cptr = &Map[Cell(cell2.X + m, cell2.Y + n + 3)];
						cptr->Height = CellHeight - (char)m - 1;
						cptr->Ramp = 3;
						cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 2);
						cptr->SubTile = 0;
					}
				}

				return(true);
			}
		}
	}
	return(false);
}


bool MapRegionClass::Build_Corner_Ramp_NE(Cell const & cell1, Cell const & cell2, int region_id)
{
	int dx = cell1.X - cell2.X;
	if (dx >= 3) {
		int dy = cell1.Y - cell2.Y;
		if (dy >= 3) {
			Rect rect(cell2.X - 2, cell2.Y - 7, dx + 10, dy + 10);
			if (Is_Ramp_Area_Clear(rect, region_id)) {

				Flatten_Area(Rect(rect.X, rect.Y, rect.Width, 7), region_id);
				Flatten_Area(Rect(cell1.X + 1, rect.Y, 7, rect.Height), region_id);
				Flatten_Area(Rect(cell2.X, cell2.Y, 1, 2));
				Flatten_Area(Rect(cell1.X - 1, cell1.Y, 2, 1));
				Flatten_Area(Rect(cell2.X + 1, cell2.Y + 1, cell1.X - cell2.X - 1, cell1.Y - cell2.Y - 1));

				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 2), Cell(cell1.X, cell1.Y - 2), region_id, CellHeight);
				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 4), Cell(cell2.X, cell2.Y - 3), region_id, CellHeight);

				for (int i = 0; i < 4; ++i) {
					CellClass * cptr = &Map[Cell(cell1.X + i, cell2.Y - i)];
					cptr->Height = CellHeight - (char)i - 1;
					cptr->Ramp = 6;
					cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 5);
					cptr->SubTile = 0;
				}

				for (int j = 0; j < 4; ++j) {
					for (int k = 0; k < cell1.Y - cell2.Y + j - 3; ++k) {
						CellClass * cptr = &Map[Cell(cell1.X + j, cell1.Y - k - 3)];
						cptr->Height = CellHeight - (char)j - 1;
						cptr->Ramp = 3;
						cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 2);
						cptr->SubTile = 0;
					}
				}

				for (int m = 0; m < 4; ++m) {
					for (int n = 0; n < cell1.X - cell2.X + m - 3; ++n) {
						CellClass * cptr = &Map[Cell(cell2.X + n + 3, cell2.Y - m)];
						cptr->Height = CellHeight - (char)m - 1;
						cptr->Ramp = 2;
						cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 1);
						cptr->SubTile = 0;
					}
				}

				return(true);
			}
		}
	}
	return(false);
}


bool MapRegionClass::Build_Corner_Ramp_NW(Cell const & cell2, Cell const & cell1, int region_id)
{
	int dx = cell2.X - cell1.X;
	if (dx >= 3) {
		int dy = cell1.Y - cell2.Y;
		if (dy >= 3) {
			Rect rect(cell1.X - 7, cell2.Y - 7, dx + 10, dy + 10);
			if (Is_Ramp_Area_Clear(rect, region_id)) {

				Flatten_Area(Rect(rect.X, rect.Y, rect.Width, 7), region_id);
				Flatten_Area(Rect(rect.X, rect.Y, 7, rect.Height), region_id);
				Flatten_Area(Rect(cell2.X, cell2.Y, 1, 2));
				Flatten_Area(Rect(cell1.X, cell1.Y, 2, 1));
				Flatten_Area(Rect(cell1.X + 1, cell2.Y + 1, cell2.X - cell1.X - 1, cell1.Y - cell2.Y - 1));

				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 5), cell2 - Cell(2, 3), region_id, CellHeight);
				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 6), cell2 - Cell(1, 1), region_id, CellHeight);
				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 8), cell1 - Cell(3, 2), region_id, CellHeight);
				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 9), cell1 - Cell(1, 1), region_id, CellHeight);

				for (int i = 0; i < 4; ++i) {
					CellClass * cptr = &Map[Cell(cell1.X - i, cell2.Y - i)];
					cptr->Height = CellHeight - (char)i - 1;
					cptr->Ramp = 5;
					cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 4);
					cptr->SubTile = 0;
				}

				for (int j = 0; j < 4; ++j) {
					for (int k = 0; k < cell2.X - cell1.X + j - 3; ++k) {
						CellClass * cptr = &Map[cell2 - Cell(k + 3, j)];
						cptr->Height = CellHeight - (char)j - 1;
						cptr->Ramp = 2;
						cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 1);
						cptr->SubTile = 0;
					}
				}

				for (int m = 0; m < 4; ++m) {
					for (int n = 0; n < cell1.Y - cell2.Y + m - 3; ++n) {
						CellClass * cptr = &Map[cell1 - Cell(m, n + 3)];
						cptr->Height = CellHeight - (char)m - 1;
						cptr->Ramp = 1;
						cptr->ITType = IsometricTileTypeClass::RampStart;
						cptr->SubTile = 0;
					}
				}

				return(true);
			}
		}
	}
	return(false);
}


bool MapRegionClass::Build_Corner_Ramp_SW(Cell const & cell1, Cell const & cell2, int region_id)
{
	int dx = cell2.X - cell1.X;
	if (dx >= 3) {
		int dy = cell2.Y - cell1.Y;
		if (dy >= 3) {
			Rect rect(cell1.X - 7, cell1.Y - 4, dx + 10, dy + 10);
			if (Is_Ramp_Area_Clear(rect, region_id)) {
				Flatten_Area(Rect(rect.X, rect.Y, 7, rect.Height), region_id);
				Flatten_Area(Rect(rect.X, cell2.Y + 1, rect.Width, 7), region_id);
				Flatten_Area(Rect(cell1.X, cell1.Y, 2, 1));
				Flatten_Area(Rect(cell2.X, cell2.Y - 1, 1, 2));
				Flatten_Area(Rect(cell1.X + 1, cell1.Y + 1, cell2.X - cell1.X - 1, cell2.Y - cell1.Y - 1));

				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 7), Cell(cell1.X - 3, cell1.Y), region_id, CellHeight);
				MapGeneratorClass::Place_Tile((IsometricTileType)(IsometricTileTypeClass::SlopeSetPieces + 1), Cell(cell2.X - 2, cell2.Y), region_id, CellHeight);

				for (int i = 0; i < 4; ++i) {
					CellClass * cptr = &Map[Cell(cell1.X - i, cell2.Y + i)];
					cptr->Height = CellHeight - (char)i - 1;
					cptr->Ramp = 8;
					cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 7);
					cptr->SubTile = 0;
				}

				for (int j = 0; j < 4; ++j) {
					for (int k = 0; k < cell2.Y - cell1.Y + j - 3; ++k) {
						CellClass * cptr = &Map[Cell(cell1.X - j, cell1.Y + k + 3)];
						cptr->Height = CellHeight - (char)j - 1;
						cptr->Ramp = 1;
						cptr->ITType = IsometricTileTypeClass::RampStart;
						cptr->SubTile = 0;
					}
				}

				for (int m = 0; m < 4; ++m) {
					for (int n = 0; n < cell2.X - cell1.X + m - 3; ++n) {
						CellClass * cptr = &Map[Cell(cell2.X - n - 3, cell2.Y + m)];
						cptr->Height = CellHeight - (char)m - 1;
						cptr->Ramp = 4;
						cptr->ITType = (IsometricTileType)(IsometricTileTypeClass::RampStart + 3);
						cptr->SubTile = 0;
					}
				}

				return(true);
			}
		}
	}
	return(false);
}


// The area may only have cells of this region and of region id.
bool MapRegionClass::Is_Ramp_Area_Clear(Rect & rect, int id)
{
	if (Map.In_Local_Radar(Cell(rect.X, rect.Y)) &&
		Map.In_Local_Radar(Cell(rect.X + rect.Width - 1, rect.Y)) &&
		Map.In_Local_Radar(Cell(rect.X, rect.Y + rect.Height - 1)) &&
		Map.In_Local_Radar(Cell(rect.X + rect.Width - 1,rect.Y + rect.Height - 1))) {

		for (int y = rect.Y; y < rect.Y + rect.Height; y++) {
			for (int x = rect.X; x < rect.X + rect.Width; x++) {
				Cell cell(x, y);
				int rid = CellData::Get_Region(cell);
				if (rid != ID && rid != id) {
					return(false);
				}
				CellClass * cptr = &Map[cell];
				if (!cptr->Is_Tile_Clear()) {
					return(false);
				}
			}
		}
		return(true);
	}
	return(false);
}


void MapRegionClass::Flatten_Area(Rect const & rect, int region_id)
{
	for (int y = rect.Y; y < rect.Y + rect.Height; y++) {
		for (int x = rect.X; x < rect.X + rect.Width; x++) {
			Cell cell(x, y);
			if (My_In_Radar(cell)) {
				CellData::Set_Region(cell, region_id);
				CellClass * cellptr = &Map[cell];
				cellptr->Height = From_ID(region_id)->CellHeight;
			}
		}
	}
}


void MapRegionClass::Flatten_Area(Rect const & rect)
{
	for (int y = rect.Y; y < rect.Y + rect.Height; y++) {
		for (int x = rect.X; x < rect.X + rect.Width; x++) {
			Cell cell(x, y);
			if (My_In_Radar(cell)) {
				CellData::Set_Region(cell, ID);
				Map[cell].Height = CellHeight;
			}
		}
	}
}


MapRegionClass * MapRegionClass::From_ID(int id)
{
	for (int i = 0; i < MapRegions.Count(); i++) {
		if (MapRegions[i]->ID == id) {
			return(MapRegions[i]);
		}
	}
	return(NULL);
}


bool Generate_Starting_Points(void)
{
	int zone = Map.Zone_Reset();

	int region_size_threshold = std::max(600.0, ((double)RandomMapGen.LocalHeight * (double)RandomMapGen.LocalWidth * 0.06));

	DynamicVectorClass<Cell> *cells = new DynamicVectorClass<Cell>;
	cells->Set_Growth_Step(200);

	DynamicVectorClass<int> *regions = new DynamicVectorClass<int>;

	int i;
	for (i = 0; i < MapRegionClass::MapRegions.Count(); i++) {
		MapRegionClass::MapRegions[i]->Recount_Cells();
	}

	for (i = 0; i < MapRegionClass::MapRegions.Count(); i++) {
		MapRegionClass *region = MapRegionClass::MapRegions[i];
		if (region->CellCount > region_size_threshold) {
			if (Map.Get_Cell_Zone(region->Pick_Random_Clear_Cell(), MZONE_NORMAL, false) == zone) {
				regions->Add(region->ID);
			}
		}
	}

	// Pick 15 random cells per player that are away from the edge of the map and have enough room.
	Rect bounds(Map.LocalRect.X + 4, Map.LocalRect.Y + 4, Map.LocalRect.Width - 8, Map.LocalRect.Height - 8);

	while (cells->Count() < 15 * RandomMapGen.SeedData.NumPlayers) {
		Cell c(0,0);

		if (regions->Count() > 0) {
			c = MapRegionClass::Pick_Random_Clear_Cell_In_Zone(zone, (*regions)[Pick_Random_UInt(0, regions->Count() - 1)]);
		} else {
			c = MapRegionClass::Pick_Random_Clear_Map_Cell();
		}

		if (c != Cell(0,0)) {
			Rect rect(c.X - 5, c.Y - 5, 10, 10);
			if (MapGeneratorClass::Can_Place_Paved_Road(rect, false, false) && Map.In_Area_Radar(bounds, c, true)) {
				cells->Add(c);
			}
		}
	}

	if (cells->Count() < RandomMapGen.SeedData.NumPlayers) {
		if (cells != NULL) {
			delete cells;
		}
		if (regions != NULL) {
			delete regions;
		}

		return(false);
	}

	// The first cells of the layout become the start positions. The others get Tiberium.
	DynamicVectorClass<Cell> *layout = Pick_Spread_Cells(*cells);

	for (i = 0; i < RandomMapGen.SeedData.NumPlayers; i++) {
		Scen->Set_Waypoint(i, (*layout)[i]);
		Map[Scen->Get_Waypoint_Cell(i)].IsWaypoint = true;
	}

	for (i = 0; i < RandomMapGen.SeedData.NumPlayers; i++) {
		if (layout->Count() > 0) {
			layout->Delete_Index(0);
		}
	}

	delete TiberiumLayoutCells;
	TiberiumLayoutCells = layout;

	if (cells != NULL) {
		delete cells;
	}
	if (regions != NULL) {
		delete regions;
	}

	return(true);
}


// Returns cells that are as far away from each other as possible. Cells in different regions count
// as 20 cells farther apart.
DynamicVectorClass<Cell> * Pick_Spread_Cells(DynamicVectorClass<Cell> & cells)
{
	double max_distance = -1.0;
	int max_cell_index = -1;
	double layout_fraction = (double)RandomMapGen.SeedData.TiberiumLayout / 100.0;
	int target_count = (int)(layout_fraction * 10.0 + (double)(RandomMapGen.SeedData.NumPlayers + 3));

	DynamicVectorClass<Cell> *layout = new DynamicVectorClass<Cell>;

	int current = 0;
	int current_pos = 0;
	int first = 0;
	if (cells.Count() - 1 > 0) {
		// Start with a cell of the pair with the largest distance.
		do {
			current = first;
			Cell c1 = cells[current];
			int region1 = MapRegionClass::CellData::Get_Region(c1);

			current_pos = ++current;
			if (current < cells.Count()) {
				int c1x = c1.X;
				int c1y = c1.Y;
				do {
					Cell c2 = cells[current];
					int dx = c1x - c2.X;
					int dy = c1y - c2.Y;
					int region2 = MapRegionClass::CellData::Get_Region(c2);

					double score = std::sqrt((double)(dy * dy + dx * dx)) + (double)(region2 != region1 ? 20 : 0);

					if (current) {
						if (score > max_distance) {
							max_distance = score;
							max_cell_index = first;
						}
					}

					++current;
				} while (current < cells.Count());

				current = current_pos;
			}
			first = current;
		} while (current < cells.Count() - 1);
	}

	layout->Add(cells[max_cell_index]);

	// Always add the cell that is farthest from the ones we have.
	while (layout->Count() < target_count) {
		double best_score = -1.0;
		int best_index = -1;

		for (first = 0; first < cells.Count(); first++) {
			Cell c1 = cells[first];
			int region1 = MapRegionClass::CellData::Get_Region(c1);

			double min_score = 9999999.0;
			for (int j = 0; j < layout->Count(); j++) {
				Cell c2 = (*layout)[j];
				int dx = c1.X - c2.X;
				int dy = c1.Y - c2.Y;
				int region2 = MapRegionClass::CellData::Get_Region(c2);

				double score = std::sqrt((double)(dy * dy + dx * dx)) + (double)(region2 != region1 ? 20 : 0);
				if (score < min_score) {
					min_score = score;
				}
			}

			if (min_score > best_score) {
				best_score = min_score;
				best_index = first;
			}
		}

		layout->Add(cells[best_index]);
	}

	return(layout);
}


MapSeedClass::MapSeedClass(void) :
	Biome(BIOME_TUNDRA),
	Hills(0),
	Time(TIME_OF_DAY_AFTERNOON),
	WaterAmount(0),
	NumPlayers(2),
	Tiberium(0),
	TiberiumLayout(0),
	Vegetation(0),
	Cities(0),
	Width(0),
	Height(0),
	Accessibility(0),
	Cliffs(0),
	Seed(-1),
	TiberiumWildlife(0),
	VeinholeMonsters(0),
	UseIonStorms(0),
	UseBlueTiberium(0),
	UseTransitions(0)
{
	Extension = "SED";
	memset(MapDescription, 0, sizeof(MapDescription));
	strcpy(MapDescription, Fetch_String(TXT_RANDOM_MAP_DESCRIPTION));
	Description = MapDescription;
}


void MapSeedClass::Reset_Settings(void)
{
	MapSeedClass const defaults;

	Biome = defaults.Biome;
	Hills = defaults.Hills;
	Time = defaults.Time;
	WaterAmount = defaults.WaterAmount;
	NumPlayers = defaults.NumPlayers;
	Tiberium = defaults.Tiberium;
	TiberiumLayout = defaults.TiberiumLayout;
	Vegetation = defaults.Vegetation;
	Cities = defaults.Cities;
	Width = defaults.Width;
	Height = defaults.Height;
	Accessibility = defaults.Accessibility;
	Cliffs = defaults.Cliffs;
	Seed = defaults.Seed;
	TiberiumWildlife = defaults.TiberiumWildlife;
	VeinholeMonsters = defaults.VeinholeMonsters;
	UseIonStorms = defaults.UseIonStorms;
	UseBlueTiberium = defaults.UseBlueTiberium;
	UseTransitions = defaults.UseTransitions;
	memcpy(MapDescription, defaults.MapDescription, sizeof(MapDescription));
}


MapGeneratorClass::MapGeneratorClass(void) :
	SeedData(),
	MapSeeder(NULL),
	MapPreview(NULL),
	LocalWidth(0),
	LocalHeight(0),
	SeededWaterAmount(0),
	PlaceWaterfall(0),
	CellHeight(4)
{
	//nothing
}


MapGeneratorClass::~MapGeneratorClass(void)
{
	MapRegionClass::Destroy_Cell_Regions();

	if (RMGCellData != NULL) {
		delete [] RMGCellData;
		RMGCellData = NULL;
	}

	if (MapSeeder != NULL) {
		delete MapSeeder;
		MapSeeder = NULL;
	}

	if (MapPreview != NULL) {
		delete MapPreview;
		MapPreview = NULL;
	}
}


/// <summary>
/// Returns IDOK or IDCANCEL. The preview of the map is saved as RandMap.img.
/// </summary>
int Do_Random_Map_Dialog(bool (*callback)())
{
	RMGCallback = callback;

	LONG res = 2;	// IDCANCEL
	if (UI_Map_Generator_Dialog() == UI_MAPGEN_ACCEPT) {
		if (RandomMapGen.MapPreview == NULL || RandomMapGen.MapPreview->Get_Preview_Surface() == NULL) {
			RandomMapGen.Generate_Random_Map(true);
		}
		res = 1;	// IDOK
	}

	RMGCallback = MapGen_Call_Back;

	if (RandomMapGen.MapPreview != NULL) {
		if (RandomMapGen.MapPreview->Get_Preview_Surface() != NULL) {
			// This is a PCX file, despite its extension.
			RawFileClass file("RandMap.img");
			Write_PCX_File(file, *RandomMapGen.MapPreview->Get_Preview_Surface(), &GamePalette);
		}
		delete RandomMapGen.MapPreview;
		RandomMapGen.MapPreview = NULL;
	}

	if (RandomMapGen.MapSeeder != NULL) {
		delete RandomMapGen.MapSeeder;
		RandomMapGen.MapSeeder = NULL;
	}

	return(res);
}


void Clean_Up_RMCache(void)
{
	WIN32_FIND_DATA *ff;

	DynamicVectorClass<WIN32_FIND_DATA *> files;

	ff = new WIN32_FIND_DATA;
	HANDLE handle = FindFirstFile("rmcache\\*.mmp", ff);

	if (handle != INVALID_HANDLE_VALUE) {
		files.Add(ff);

		ff = new WIN32_FIND_DATA;
		while (FindNextFile(handle, ff) != 0) {
			files.Add(ff);
			ff = new WIN32_FIND_DATA;
		}
		FindClose(handle);
	}

	delete ff;

	while (files.Count() > 70) {
		FILETIME oldesttime;
		oldesttime.dwLowDateTime = 0xFFFFFFFF;
		oldesttime.dwHighDateTime = 0x7FFFFFFF;

		int oldest = -1;
		for (int index = 0; index < files.Count(); index++) {
			WIN32_FIND_DATA * file = files[index];

			if (file->ftLastAccessTime.dwHighDateTime != 0) {
				if (CompareFileTime(&file->ftLastAccessTime, &oldesttime) == -1) {
					oldest = index;
					oldesttime.dwLowDateTime = files[index]->ftLastAccessTime.dwLowDateTime;
					oldesttime.dwHighDateTime = files[index]->ftLastAccessTime.dwHighDateTime;
				}
			} else if (file->ftCreationTime.dwHighDateTime != 0) {
				if (CompareFileTime(&file->ftCreationTime, &oldesttime) == -1) {
					oldest = index;
					oldesttime.dwLowDateTime = files[index]->ftCreationTime.dwLowDateTime;
					oldesttime.dwHighDateTime = files[index]->ftCreationTime.dwHighDateTime;
				}
			} else if (file->ftLastWriteTime.dwHighDateTime != 0) {
				if (CompareFileTime(&file->ftLastWriteTime, &oldesttime) == -1) {
					oldest = index;
					oldesttime.dwLowDateTime = files[index]->ftLastWriteTime.dwLowDateTime;
					oldesttime.dwHighDateTime = files[index]->ftLastWriteTime.dwHighDateTime;
				}
			}
		}

		if (oldest == -1) {
			break;
		}

		if (!DeleteFile(files[oldest]->cFileName)) {
			break;
		}

		delete files[oldest];
		files.Delete_Index(oldest);
	}

	while (files.Count()) {
		delete files[0];
		files.Delete_Index(0);
	}
}


// Unused, and so is Clean_Up_RMCache.
void Do_Random_Map(bool (*callback)())
{
	if (Session.Type == GAME_INTERNET && Session.IsWDT && WDT_Get_Territory(Session.WDTTerritory) != NULL) {
		RandomMapGen.SeedData.NumPlayers = 4;
	}
	char digest[RANDOM_MAP_DIGEST_SIZE];
	CalcRandomMapDigest(digest, sizeof(digest));
	char name[128];
	snprintf(name, sizeof(name), "rmcache\\%s.mmp", digest);
	DebugString("Cache filename is %s\n", name);
	CCFileClass cfile(name);

	if (cfile.Is_Available()) {
		if (RandomMapGen.MapPreview == NULL) {
			RandomMapGen.MapPreview = new MapPreviewClass;
		}
		if (RandomMapGen.MapPreview->Read_PCX_Preview(name)) {
			RawFileClass file("RandMap.img");
			Write_PCX_File(file, *RandomMapGen.MapPreview->Get_Preview_Surface(), &GamePalette);
			delete RandomMapGen.MapPreview;
			RandomMapGen.MapPreview = NULL;
			return;
		}

		delete RandomMapGen.MapPreview;
		RandomMapGen.MapPreview = NULL;
	}

	RMGCallback = callback;
	if (RandomMapGen.SeedData.Seed == -1) {
		RandomMapGen.SeedData.Seed = Sim_Random_Pick(0U, 65535U);
	}
	RandomMapGen.Generate_Random_Map(true);
	RandomMapGen.MapPreview->Create_Preview();

	if (RandomMapGen.MapSeeder != NULL) {
		delete RandomMapGen.MapSeeder;
	}

	RandomMapGen.MapSeeder = new MapSeedClass;
	memcpy(RandomMapGen.MapSeeder, &RandomMapGen.SeedData, sizeof(RandomMapGen.SeedData));

	Scen->Set_Scenario_Name(Fetch_String(TXT_RANDOM_MAP_DESCRIPTION));
	Title_Screen_Restore();

	if (RandomMapGen.MapPreview != NULL) {
		if (RandomMapGen.MapPreview->Get_Preview_Surface() != NULL) {
			RawFileClass file("RandMap.img");
			Write_PCX_File(file, *RandomMapGen.MapPreview->Get_Preview_Surface(), &GamePalette);
			WIN32_FIND_DATA ff;
			if (FindFirstFile("rmcache", &ff) == INVALID_HANDLE_VALUE) {
				CreateDirectory("rmcache", 0);
			}
			CopyFile("RandMap.img", name, FALSE);
			Clean_Up_RMCache();
		}
		delete RandomMapGen.MapPreview;
		RandomMapGen.MapPreview = NULL;
	}

	if (RandomMapGen.MapSeeder != NULL) {
		delete RandomMapGen.MapSeeder;
		RandomMapGen.MapSeeder = NULL;
	}
}


void MapSeedClass::Randomize(void)
{
	WDTTerritory *wdt = NULL;

	if (Session.Type == GAME_INTERNET && Session.IsWDT) {

		wdt = WDT_Get_Territory(Session.WDTTerritory);
		if (wdt == NULL || wdt->UserModBiome) {
			Biome = Sim_Random_Pick<unsigned int>(BIOME_FIRST, BIOME_COUNT - 1);
		}

	} else {
		Biome = Sim_Random_Pick<unsigned int>(BIOME_FIRST, BIOME_COUNT - 1);
	}

	if (!Addon_Enabled(ADDON_FIRESTORM) && Biome == BIOME_MUTATED) {
		Biome = BIOME_TEMPERATE;
	}

	if (wdt == NULL || wdt->UserModTime) {
		Time = Sim_Random_Pick<unsigned int>(TIME_OF_DAY_FIRST, TIME_OF_DAY_COUNT - 1);
	}

	if (wdt != NULL) {
		Hills = Sim_Random_Pick(wdt->HillsMin, wdt->HillsMax);
		WaterAmount = Sim_Random_Pick(wdt->WaterMin, wdt->WaterMax);
		Tiberium = Sim_Random_Pick(wdt->TiberiumAmountMin, wdt->TiberiumAmountMax);
		TiberiumLayout = Sim_Random_Pick(wdt->TiberiumFieldsMin, wdt->TiberiumFieldsMax);
		Vegetation = Sim_Random_Pick(wdt->VegetationMin, wdt->VegetationMax);
		Cities = Sim_Random_Pick(wdt->CitiesMin, wdt->CitiesMax);
		Accessibility = Sim_Random_Pick(wdt->AccessibilityMin, wdt->AccessibilityMax);
		Cliffs = Sim_Random_Pick(wdt->CliffsMin, wdt->CliffsMax);
	} else {
		Hills = Sim_Random_Pick(0U, 100U);
		WaterAmount = Sim_Random_Pick(0U, 100U);
		Tiberium = Sim_Random_Pick(0U, 100U);
		TiberiumLayout = Sim_Random_Pick(0U, 100U);
		Vegetation = Sim_Random_Pick(0U, 100U);
		Cities = Sim_Random_Pick(0U, 100U);
		Accessibility = Sim_Random_Pick(0U, 100U);
		Cliffs = Sim_Random_Pick(0U, 100U);
	}

	if (wdt == NULL || wdt->UserModWidth) {
		Width = Sim_Random_Pick(0U, 3U);
	}

	if (wdt == NULL || wdt->UserModHeight) {
		Height = Sim_Random_Pick(0U, 3U);
	}

	if (wdt == NULL || wdt->UserModVeinholeMonsters) {
		VeinholeMonsters = Sim_Random_Pick(0U, 5U);
	}

	if (wdt == NULL || wdt->UserModTiberiumCreatures) {
		TiberiumWildlife = Sim_Random_Pick(0U, 100U) > 0.5 ? Sim_Random_Pick(0U, 100U) : 0U;
	}

	UseIonStorms = (Sim_Random_Pick(0U, 1000U) < 500 && Addon_Enabled(ADDON_FIRESTORM)) ? true : false;

	if (wdt == NULL || wdt->UserModBlueTiberium) {
		UseBlueTiberium = Sim_Random_Pick(0U, 1000U) >= 500;
	}

	if (wdt == NULL || wdt->UserModTimeTransitions) {
		UseTransitions = (Sim_Random_Pick(0U, 1000U) < 500U && Addon_Enabled(ADDON_FIRESTORM)) ? true : false;
	}

	if (wdt == NULL || wdt->UserModSeed) {
		Seed = Sim_Random_Pick(0U, 65535U);
	}
	Fixup_Settings();
}


void MapSeedClass::Fixup_WDT_Settings(void)
{
	if (Session.Type == GAME_INTERNET && Session.IsWDT) {
		WDTTerritory *wdt = WDT_Get_Territory(Session.WDTTerritory);
		if (wdt != NULL) {

			UseTransitions = wdt->TimeTransitions;

			if (wdt->Seed == 0) {
				Seed = Sim_Random_Pick(0U, 65535U);
			} else {
				Seed = wdt->Seed;
			}

			switch (wdt->Width) {
				case 0:
					Width = 0;
					break;
				case 1:
					Width = 1;
					break;
				case 2:
					Width = 2;
					break;
				case 3:
					Width = 3;
					break;
				default:
					Width = 1;
					break;

			}

			switch (wdt->Height) {
				case 0:
					Height = 0;
					break;
				case 1:
					Height = 1;
					break;
				case 2:
					Height = 2;
					break;
				case 3:
					Height = 3;
					break;
				default:
					Height = 1;
					break;
			}

			NumPlayers = 4;

			switch (wdt->Biome) {
				case 1:
					Biome = BIOME_DESERT;
					break;
				case 3:
					Biome = BIOME_TEMPERATE;
					break;
				case 2:
					Biome = BIOME_TAIGA;
					break;
				case 0:
					Biome = BIOME_TUNDRA;
					break;
				case 4:
					Biome = BIOME_MUTATED;
					break;
				default:
					Biome = BIOME_TEMPERATE;
					break;
			}

			switch (wdt->Time) {
				case 2:
					Time = TIME_OF_DAY_MORNING;
					break;
				case 0:
					Time = TIME_OF_DAY_AFTERNOON;
					break;
				case 1:
					Time = TIME_OF_DAY_DUSK;
					break;
				case 3:
					Time = TIME_OF_DAY_NIGHT;
					break;
				default:
					Time = TIME_OF_DAY_AFTERNOON;
					break;
			}

			Cliffs = wdt->CliffsDefault;
			Accessibility = wdt->AccessibilityDefault;
			Hills = wdt->HillsDefault;
			WaterAmount = wdt->WaterDefault;
			Tiberium = wdt->TiberiumAmountDefault;
			TiberiumLayout = wdt->TiberiumFieldsDefault;
			Vegetation = wdt->VegetationDefault;
			Cities = wdt->CitiesDefault;
			TiberiumWildlife = wdt->TiberiumCreatures ? 30 : 0;
			VeinholeMonsters = wdt->Veinholes;
			UseIonStorms = false;
			UseBlueTiberium = wdt->BlueTiberium ? true : false;
		}
	}
}


void MapSeedClass::Fixup_Settings(void)
{
	if (Session.Type == GAME_INTERNET && Session.IsWDT) {
		WDTTerritory *wdt = WDT_Get_Territory(Session.WDTTerritory);
		if (wdt != NULL) {
			Clamp_Setting(Cliffs, wdt->CliffsMin, wdt->CliffsMax, true);
			Clamp_Setting(Accessibility, wdt->AccessibilityMin, wdt->AccessibilityMax, true);
			Clamp_Setting(Hills, wdt->HillsMin, wdt->HillsMax, true);
			Clamp_Setting(WaterAmount, wdt->WaterMin, wdt->WaterMax, true);
			Clamp_Setting(Tiberium, wdt->TiberiumAmountMin, wdt->TiberiumAmountMax, true);
			Clamp_Setting(TiberiumLayout, wdt->TiberiumFieldsMin, wdt->TiberiumFieldsMax, true);
			Clamp_Setting(Vegetation, wdt->VegetationMin, wdt->VegetationMax, true);
			Clamp_Setting(Cities, wdt->CitiesMin, wdt->CitiesMax, true);
		}
	}

	if (Biome >= BIOME_COUNT) {
		Biome = BIOME_COUNT - 1;
	} else if (Biome < BIOME_FIRST) {
		Biome = BIOME_FIRST;
	}

	if (Biome == BIOME_MUTATED && !Addon_Enabled(ADDON_FIRESTORM)) {
		Biome = BIOME_TEMPERATE;
	}

	// With Firestorm, blue Tiberium can't be turned off.
	if (Addon_Enabled(ADDON_FIRESTORM)) {
		UseBlueTiberium = true;
	} else {
		TiberiumWildlife = 0;
		VeinholeMonsters = 0;
		UseIonStorms = false;
		UseTransitions = false;
		UseBlueTiberium = false;
	}

	if (Time >= TIME_OF_DAY_COUNT) {
		Time = TIME_OF_DAY_COUNT - 1;
	} else if (Time < TIME_OF_DAY_FIRST) {
		Time = TIME_OF_DAY_FIRST;
	}

	if (Hills > 100) {
		Hills = 100;
	} else if (Hills < 0) {
		Hills = 0;
	}

	if (WaterAmount > 100) {
		WaterAmount = 100;
	} else if (WaterAmount < 0) {
		WaterAmount = 0;
	}

	if (NumPlayers > MAX_PLAYERS) {
		NumPlayers = MAX_PLAYERS;
	} else if (NumPlayers < 2) {
		NumPlayers = 2;
	}

	if (Tiberium > 100) {
		Tiberium = 100;
	} else if (Tiberium < 1) {
		Tiberium = 1;
	}

	if (TiberiumLayout > 100) {
		TiberiumLayout = 100;
	} else if (TiberiumLayout < 0) {
		TiberiumLayout = 0;
	}

	if (Vegetation > 100) {
		Vegetation = 100;
	} else if (Vegetation < 0) {
		Vegetation = 0;
	}

	if (Cities > 100) {
		Cities = 100;
	} else if (Cities < 0) {
		Cities = 0;
	}

	if (Width >= 4) {
		Width = 4 - 1;
	} else if (Width < 0) {
		Width = 0;
	}

	if (Height >= 4) {
		Height = 4 - 1;
	} else if (Height < 0) {
		Height = 0;
	}

	if (Accessibility > 100) {
		Accessibility = 100;
	} else if (Accessibility < 0) {
		Accessibility = 0;
	}

	if (Cliffs > 100) {
		Cliffs = 100;
	} else if (Cliffs < 0) {
		Cliffs = 0;
	}

	if (Seed > 65535) {
		Seed = 65535;
	} else if (Seed < 0) {
		Seed = 0;
	}

	if (VeinholeMonsters < 0) {
		VeinholeMonsters = 0;
	} else if (VeinholeMonsters > 5) {
		VeinholeMonsters = 5;
	}

	if (TiberiumWildlife < 0) {
		TiberiumWildlife = 0;
	} else if (TiberiumWildlife > 100) {
		TiberiumWildlife = 100;
	}
}


/// <summary>
/// Checks a setting against its limits.
/// </summary>
/// <param name="use_midpoint">Replace a wrong value with the middle of the range instead of the
/// nearest limit.</param>
void MapSeedClass::Clamp_Setting(int & setting, int min, int max, bool use_midpoint) const
{
	int value = setting;

	if (value > max) {
		if (use_midpoint) {
			value = (max + min) >> 1;
		} else {
			value = max;
		}
		setting = value;
	} else if (value < min) {
		if (use_midpoint) {
			value = (max + min) >> 1;
		} else {
			value = min;
		}
		setting = value;
	}
}


/// <summary>
/// Shows the dialog for saving if name is NULL.
/// </summary>
bool MapSeedClass::Save(const char * name)
{
	if (name) {
		return(Save_File(name, MapDescription));
	}

	MapDescription[0] = 0;
	if (BASECLASS::Save(MapDescription, sizeof(MapDescription))) {
		return(true);
	}
	return(false);
}


// RandMap.Sed is the current map. The maps that the player saved are in the folder for saved games.
static bool Is_Shared_Map_File(char const * file_name)
{
	return(stricmp(file_name, RANDOM_MAP_FILE_NAME) == 0);
}


/// <summary>
/// Returns true even if the file couldn't be written.
/// </summary>
bool MapSeedClass::Save_File(const char * file_name, const char * descr)
{
	if (file_name != NULL) {
		DebugString("Saving random map: %s - %s\n", file_name, descr);
		CCFileClass shared(file_name);
		RawFileClass owned(Saved_Game_Name(file_name).c_str());
		FileClass & file = Is_Shared_Map_File(file_name) ? (FileClass &)shared : (FileClass &)owned;
		INIClass ini;
		ini.Put_String("RandomMap", "Description", descr);
		ini.Put_Int("RandomMap", "Width", Width, 0);
		ini.Put_Int("RandomMap", "Height", Height, 0);
		ini.Put_Int("RandomMap", "NumPlayers", NumPlayers, 0);
		ini.Put_Int("RandomMap", "Seed", Seed, 0);
		ini.Put_Int("RandomMap", "Biome", Biome, BIOME_FIRST);
		ini.Put_Int("RandomMap", "Time", Time, TIME_OF_DAY_FIRST);
		ini.Put_Int("RandomMap", "RegionSize", Cliffs, 0);
		ini.Put_Int("RandomMap", "Ruggedness", Hills, 0);
		ini.Put_Int("RandomMap", "Accessibility", Accessibility, 0);
		ini.Put_Int("RandomMap", "WaterAmount", WaterAmount, 0);
		ini.Put_Int("RandomMap", "Tiberium", Tiberium, 0);
		ini.Put_Int("RandomMap", "TiberiumLayout", TiberiumLayout, 0);
		ini.Put_Int("RandomMap", "Vegetation", Vegetation, 0);
		ini.Put_Int("RandomMap", "UrbanPresence", Cities, 0);
		ini.Put_Int("RandomMap", "VeinholeMonsters", VeinholeMonsters, 0);
		ini.Put_Int("RandomMap", "TiberiumWildlife", TiberiumWildlife, 0);
		ini.Put_Bool("RandomMap", "UseIonStorms", UseIonStorms);
		ini.Put_Bool("RandomMap", "UseBlueTiberium", UseBlueTiberium);
		ini.Put_Bool("RandomMap", "UseTransitions", UseTransitions);
		ini.Save(file);
		return(true);
	}
	return(false);
}


int MapSeedClass::Save_Confirmation(void) const
{
	return(TXT_GAME_WAS_SAVED);
}


/// <summary>
/// Shows the dialog for loading if name is NULL. Call Fixup_Settings afterwards.
/// </summary>
bool MapSeedClass::Load(const char * name)
{
	if (name) {
		return(Load_File(name));
	}

	if (BASECLASS::Load()) {
		return(true);
	}
	return(false);
}


bool MapSeedClass::Load_File(const char * file_name)
{
	if (file_name != NULL) {
		DebugString("Loading random map: %s\n", file_name);
		CCFileClass shared(file_name);
		RawFileClass owned(Saved_Game_Name(file_name).c_str());
		FileClass & file = Is_Shared_Map_File(file_name) ? (FileClass &)shared : (FileClass &)owned;
		INIClass ini;

		if (ini.Load(file)) {
			Read_INI(ini);
			return(true);
		}
	}
	return(false);
}


void MapSeedClass::Read_INI(INIClass const & ini)
{
	Reset_Settings();
	ini.Get_String("RandomMap", "Description", Fetch_String(TXT_RANDOM_MAP_DESCRIPTION), MapDescription, sizeof(MapDescription));
	Width = ini.Get_Int("RandomMap", "Width", Width);
	Height = ini.Get_Int("RandomMap", "Height", Height);
	NumPlayers = ini.Get_Int("RandomMap", "NumPlayers", NumPlayers);
	Seed = ini.Get_Int("RandomMap", "Seed", Seed);
	Biome = ini.Get_Int("RandomMap", "Biome", Biome);
	Time = ini.Get_Int("RandomMap", "Time", Time);
	Cliffs = ini.Get_Int("RandomMap", "RegionSize", Cliffs);
	Hills = ini.Get_Int("RandomMap", "Ruggedness", Hills);
	Accessibility = ini.Get_Int("RandomMap", "Accessibility", Accessibility);
	WaterAmount = ini.Get_Int("RandomMap", "WaterAmount", WaterAmount);
	Tiberium = ini.Get_Int("RandomMap", "Tiberium", Tiberium);
	TiberiumLayout = ini.Get_Int("RandomMap", "TiberiumLayout", TiberiumLayout);
	Vegetation = ini.Get_Int("RandomMap", "Vegetation", Vegetation);
	Cities = ini.Get_Int("RandomMap", "UrbanPresence", Cities);
	VeinholeMonsters = ini.Get_Int("RandomMap", "VeinholeMonsters", VeinholeMonsters);
	TiberiumWildlife = ini.Get_Int("RandomMap", "TiberiumWildlife", TiberiumWildlife);
	UseIonStorms = ini.Get_Bool("RandomMap", "UseIonStorms", UseIonStorms);
	UseBlueTiberium = ini.Get_Bool("RandomMap", "UseBlueTiberium", UseBlueTiberium);
	UseTransitions = ini.Get_Bool("RandomMap", "UseTransitions", UseTransitions);
}


bool MapSeedClass::Delete(void)
{
	return(BASECLASS::Delete());
}


bool MapSeedClass::Delete_File(const char * file_name)
{
	return(BASECLASS::Delete_File(file_name));
}


bool MapSeedClass::Read_File(FileEntryClass * entry, WIN32_FIND_DATAA * ff)
{
	char buffer[128];

	if (entry != NULL && ff != NULL) {
		if (stricmp(ff->cFileName, RANDOM_MAP_FILE_NAME)) {
			RawFileClass file(Saved_Game_Name(ff->cFileName).c_str());
			INIClass ini;
			if (ini.Load(file)) {
				if (ini.Get_String("RandomMap", "Description", 0, buffer, sizeof(buffer)) > 0 )
				{
					strncpy(entry->Descr, buffer, sizeof(buffer));
					entry->Valid = true;
				} else {
					entry->Descr[0] = 0;
					entry->Valid = false;
				}
				entry->Scenario = 0;
				entry->House = HOUSE_FIRST;
				strncpy(entry->Filename, ff->cFileName, sizeof(entry->Filename));
				if (!strlen(entry->Filename)) {
					strncpy(entry->Filename, ff->cAlternateFileName, sizeof(entry->Filename));
				}
				entry->DateTime.dwHighDateTime = ff->ftLastWriteTime.dwHighDateTime;
				entry->DateTime.dwLowDateTime = ff->ftLastWriteTime.dwLowDateTime;
				return(true);
			}
		}
	}
	return(false);
}


double Random_Fraction(void)
{
	return RMG_RANDOM_DOUBLE(1);
}


// Both limits are included.
unsigned int Pick_Random_UInt(unsigned int minval, unsigned int maxval)
{
	unsigned int value = 0;
	while (true) {
		value = ((Random_Fraction() * (maxval - minval + 1)) + (double)minval);
		if (value <= maxval) {
			break;
		}
	}
	return(value);
}


NormalDistribution::NormalDistribution(double (*function)(void))
{
	HasSpare = false;
	Spare = 0;
	Rand = function;
}


double NormalDistribution::operator ()(void)
{
	if (HasSpare) {
		HasSpare = false;
		return Spare;
	}

	double u = 0.0;
	double v = 0.0;
	double s = 0.0;

	do {
		u = 2.0 * Rand() - 1.0;
		v = 2.0 * Rand() - 1.0;
		s = v * v + u * u;
	} while (s >= 1.0 || s == 0.0);

	double l = DetMath::log(s);
	s = std::sqrt((-l - l) / s);
	Spare = s * v;
	HasSpare = true;
	return(s * u);
}


double Sample_Normal(double mean, double standard_dev)
{
	return(standard_dev * RMGGaussian() + mean);
}


// If the mean is too far outside the limits, the middle between them is used instead.
double Sample_Truncated_Normal(double mean, double scale, double lower_bound, double upper_bound)
{
	double value;

	if (mean - scale > upper_bound || mean + scale < lower_bound) {
		scale = (upper_bound - lower_bound) * 0.5;
		mean = scale + lower_bound;
	}
	do {
		do {
			//value = scale * RMGGaussian() + mean;
			value = Sample_Normal(mean, scale);
		}
		while (value < lower_bound);
	}
	while (value > upper_bound);
	return(value);
}


/// <summary>
/// Call SeedData.Fixup_Settings first.
/// </summary>
/// <param name="full_init">True for the preview in the menu, false when a game starts.</param>
/// <param name="scenario">The keys of the map are added to this INI, which is then read like a
/// scenario. It can be NULL and is only read if full_init is false.</param>
ScenarioState MapGeneratorClass::Generate_Random_Map(bool full_init, CCINIClass * scenario)
{
	if (RMGCallback != NULL) RMGCallback();

	RMGRandom = Random2Class(SeedData.Seed);
	// A spare number of the previous map would change this one.
	RMGGaussian = NormalDistribution(Random_Fraction);

	if (RMGCallback != NULL) RMGCallback();

	if (!Scen->IsReadingScenario) {
		Progress.Initialize(100, 1, true);
		Progress.Set_Graphic_Data("PROGBAR2.SHP");
		Progress.Display_Progress();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Init random map\n");

	ScenarioState const state = Init_Map(full_init, scenario);
	if (state != ScenarioState::Ok) {
		Progress.End_Dialog();
		return(state);
	}

	if (RMGCallback != NULL) RMGCallback();

	ScenarioInit++;

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Seeding water\n");

	if (SeedData.WaterAmount != 0) {
		Seed_Water();
	}

	Update_Progress(55);

	if (RMGCallback != NULL) RMGCallback();

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	if (RMGCallback != NULL) RMGCallback();

	if (SeedData.Biome == BIOME_TUNDRA) {
		DebugString("RMG: Smooting ice\n");
		Smooth_Ice();
	}

	Update_Progress(60);

	if (RMGCallback != NULL) RMGCallback();

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Init regions\n");

	Init_Regions();

	Update_Progress(65);

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Making regions\n");

	if (SeedData.Biome != BIOME_TUNDRA) {
		MapRegionClass::Make_Ice_Regions();
	}
	MapRegionClass::Make_Regions();
	Map.Build_All_Cliffs(0, -1);

	Update_Progress(70);

	if (RMGCallback != NULL) RMGCallback();

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Recalculating cell attributes\n");
	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		cptr->Recalc_Attributes();
		cptr = Map.Iterate();
	}

	if (RMGCallback != NULL) RMGCallback();

	Update_Progress(75);

	DebugString("RMG: Creating starting points\n");

	bool ok = false;
	while (!ok) {
		ok = Generate_Starting_Points();
		if (ok) {
			ok = Init_Start_Points();
		}
	}

	DebugString("RMG: Adding lights\n");
	Generate_Lights();

	DebugString("RMG: Adding veinholes\n");
	if (!TheaterClass::As_Reference(Scen->Theater).IsArctic) {
		Generate_Veinholes();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Creating tiberium\n");
	Create_Tiberium();

	if (RMGCallback != NULL) RMGCallback();

	if (TiberiumLayoutCells != NULL) {
		delete TiberiumLayoutCells;
		TiberiumLayoutCells = NULL;
	}

	DebugString("RMG: Recalculating cell attributes\n");
	Map.Reset_Iterator();
	cptr = Map.Iterate();
	while (cptr != NULL) {
		cptr->Recalc_Attributes();
		cptr = Map.Iterate();
	}

	Update_Progress(80);

	if (RMGCallback != NULL) RMGCallback();

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Generating urban areas\n");

	if (SeedData.Biome == BIOME_TEMPERATE || SeedData.Biome == BIOME_DESERT || SeedData.Biome == BIOME_MUTATED) {
		Generate_Urban_Areas();
	} else {
		Generate_Rural_Areas();
	}

	Update_Progress(85);

	if (RMGCallback != NULL) RMGCallback();

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Recalculating cell attributes\n");
	Map.Reset_Iterator();
	cptr = Map.Iterate();
	while (cptr != NULL) {
		cptr->Recalc_Attributes();
		cptr = Map.Iterate();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Creating hills\n");
	Generate_Hills();

	Update_Progress(90);

	if (RMGCallback != NULL) RMGCallback();

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Creating LATs, rocks etc\n");

	if (SeedData.Biome == BIOME_DESERT || SeedData.Biome == BIOME_TEMPERATE || SeedData.Biome == BIOME_MUTATED) {
		Seed_Vegetation();
		Generate_Vegetation();
	} else {
		Seed_Arctic_Vegetation();
		Generate_Arctic_Vegetation();
	}

	if (RMGCallback != NULL) RMGCallback();

	Update_Progress(95);

	if (RMGCallback != NULL) RMGCallback();

	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
	}

	ScenarioInit--;

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Recalculating cell attributes\n");
	Map.Reset_Iterator();
	cptr = Map.Iterate();
	while (cptr != NULL) {
		cptr->Recalc_Attributes();
		cptr = Map.Iterate();
	}

	if (RMGCallback != NULL) RMGCallback();

	VeinholeMonsterClass::Init_Vein_Growth_System(true);
	TiberiumClass::Init_Tiberium_Growth_System();
	TiberiumClass::Init_Tiberium_Spread_System();

	DebugString("RMG: Cleanup\n");

	SeededWaterAmount = 0;
	WorkingRegionID = 0;

	if (RMGCellData != NULL) {
		delete [] RMGCellData;
		RMGCellData = NULL;
	}

	for (int i = MapRegionClass::MapRegions.Count() - 1; i >= 0; i--) {
		MapRegionClass * region = MapRegionClass::MapRegions[i];
		if (region != NULL) {
			delete region;
		}
	}

	MapRegionClass::TotalCount = 0;
	Map.Overpass();
	DebugString("RMG: Compute Radar Image\n");
	Map.Set_Local_Dimensions(Map.LocalRect);
	Map.Compute_Radar_Image();

	Update_Progress(100);

	DebugString("RMG: Done\n");

	Progress.End_Dialog();
	return(ScenarioState::Ok);
}


void MapGeneratorClass::Cleanup(void)
{
	SeededWaterAmount = 0;
	WorkingRegionID = 0;

	if (RMGCellData != NULL) {
		delete [] RMGCellData;
		RMGCellData = NULL;
	}

	for (int i = MapRegionClass::MapRegions.Count() - 1; i >= 0; i--) {
		MapRegionClass * region = MapRegionClass::MapRegions[i];
		if (region != NULL) {
			delete region;
		}
	}

	MapRegionClass::TotalCount = 0;
	Map.Overpass();
	DebugString("RMG: Compute Radar Image\n");
	Map.Set_Local_Dimensions(Map.LocalRect);
	Map.Compute_Radar_Image();
}


ScenarioState MapGeneratorClass::Init_Map(bool full_init, CCINIClass * scenario)
{
	int biome = SeedData.Biome;

	char const *_theaters[BIOME_COUNT] = {
		"SNOW",
		"SNOW",
		"TEMPERATE",
		"TEMPERATE",
		"TEMPERATE",
	};

	char const *_fills[BIOME_COUNT] = {
		"Clear",
		"Clear",
		"Clear",
		"Clear",
		"Clear"
	};

	double _tod_values[TIME_OF_DAY_COUNT] = {
		0.75,
		1.0,
		0.75,
		0.5
	};

	double tod = _tod_values[SeedData.Time];

	auto _biome_to_theater = [&_theaters](int index) {
		TheaterType theater = TheaterClass::From_Name(_theaters[index]);
		if (theater == THEATER_NONE) {
			DebugString("RMG: No theater is declared as \"%s\"; generating in %s.\n",
				_theaters[index], TheaterClass::As_Reference(THEATER_FIRST).Name());
			return(THEATER_FIRST);
		}
		return(theater);
	};

	double scale = TheaterClass::As_Reference(_biome_to_theater(biome)).IsArctic ? 0.75 : 1.0;

	// In cells, for 2 to 8 players.
	static const int _width_min[] = {50, 65, 75, 85, 100, 120, 135};
	static const int _width_max[] = {100, 115, 128, 140, 160, 170, 175};
	static const int _height_min[] = {50, 65, 75, 85, 100, 120, 135};
	static const int _height_max[] = {100, 115, 128, 140, 160, 170, 175};

	int size_index = SeedData.NumPlayers - 2;
	float width_frac = SeedData.Width * (1.0f / 3.0f);
	float height_frac = SeedData.Height * (1.0f / 3.0f);
	LocalWidth = (int)std::lerp((double)_width_min[size_index], (double)_width_max[size_index], (double)width_frac);
	LocalHeight = (int)std::lerp((double)_height_min[size_index], (double)_height_max[size_index], (double)height_frac);

	// Keys that the scenario already has are overwritten.
	CCINIClass generated;
	CCINIClass & ini = scenario != NULL ? *scenario : generated;

	Rect size(0, 0, LocalWidth + 4, LocalHeight + 12);
	Rect lsize(2, 5, LocalWidth, LocalHeight);

	CellHeight = 4;

	ini.Put_String("Map", "Theater", _theaters[biome]);
	ini.Put_Rect("Map", "Size", size);
	ini.Put_Rect("Map", "LocalSize", lsize);
	ini.Put_Int("Map", "Level", CellHeight, 0);
	ini.Put_String("Map", "Fill", _fills[biome]);
	ini.Put_String(HouseTypes[HOUSE_GOOD]->IniName, "TechLevel", "0");
	ini.Put_String("Basic", "Player", HouseTypes[HOUSE_GOOD]->IniName);
	ini.Put_Float("Lighting", "Ambient", tod * scale);
	ini.Put_Float("Lighting", "Red", 1.0);
	ini.Put_Float("Lighting", "Green", 1.0);
	ini.Put_Float("Lighting", "Blue", 1.0);
	ini.Put_Float("Lighting", "Ground", 0.0);
	ini.Put_Float("Lighting", "Level", 0.01);

	if (!Scen->IsReadingScenario) {
		Progress.Set_Progress_Percent(0, 1);
	}

	if (RMGCallback != NULL) RMGCallback();

	// When a game starts, read the INI like a normal scenario. For the preview, reset the map here.
	TiberiumClass::Deinit_Tiberium_Spread_System();
	TiberiumClass::Deinit_Tiberium_Growth_System();
	if (!full_init) {
		ScenarioInit++;
		Scen->Set_Scenario_Name("");
		if (Debug_Map) {
			Clear_Scenario();
		}
		ScenarioState const state = Read_Scenario_INI(ini, true);
		if (state != ScenarioState::Ok) {
			DebugString("RMG: The scenario did not read back cleanly.\n");
			ScenarioInit--;
			return(state);
		}
		Fill_In_Data();
		Cell c;
		c.Y = Map.PlayRect.Width / 2 + Map.PlayRect.Height / 2;
		c.X = c.Y + 1;
		Scen->Set_Waypoint(WAYPT_REINF, c);
		Scen->Set_Waypoint(Scen->Home, Scen->Get_Waypoint_Cell(WAYPT_REINF));
		Map[Scen->Get_Waypoint_Cell(Scen->Home)].IsWaypoint = true;
		Map.Set_Tactical_Position(Scen->Get_Waypoint_Coord(Scen->Home));
	} else {

		Scen->Reset();
		if (MapPreview == NULL) {
			MapPreview = new MapPreviewClass;
		}

		Update_Progress(2);

		bool changed = true;
		TheaterType last = Scen->Theater;
		TheaterType theater = _biome_to_theater(SeedData.Biome);

		if (MapSeeder != NULL) {
			last = _biome_to_theater(MapSeeder->Biome);
			if (MapSeeder->Width == SeedData.Width && MapSeeder->Height == SeedData.Height && last == theater
					&& MapSeeder->NumPlayers == SeedData.NumPlayers) {
				changed = false;
			}
		}

		if (RMGCallback != NULL) RMGCallback();

		// Delete all objects, but keep the tile types.
		if (MapSeeder == NULL || theater != last || changed) {
			for (int index = AbstractTypes.Count() - 1; index >= 0; index--) {
				if (AbstractTypes[index]->What_Am_I() == RTTI_ISOTILETYPE) {
					AbstractTypes.Delete_Index(index);
				}
			}

			if (RMGCallback != NULL) RMGCallback();

			Delete_All_Objects();

			if (RMGCallback != NULL) RMGCallback();

			for (int tile_index = 0; tile_index < IsometricTileTypes.Count(); tile_index++) {
				AbstractTypes.Add(IsometricTileTypes[tile_index]);
			}
		}

		Update_Progress(5);

		if (RMGCallback != NULL) RMGCallback();

		// Set the new size, and clear the map.
		if (changed) {
			Map.Init_Clear();
			Map.Set_Map_Dimensions(size, true, 0, true);
			Map.Set_Local_Dimensions(lsize);
			if (TacticalMap != NULL) {
				delete TacticalMap;
			}
			TacticalMap = new Tactical;
			TacticalMap->Reset_Dirty_Rectangles();
		}

		Update_Progress(10);

		while (Units.Count() > 0) {
			delete Units[Units.Count() - 1];
		}

		while (Infantry.Count() > 0) {
			delete Infantry[Infantry.Count() - 1];
		}

		while (Buildings.Count() > 0) {
			delete Buildings[Buildings.Count() - 1];
		}

		while (Terrains.Count() > 0) {
			delete Terrains[Terrains.Count() - 1];
		}

		VeinholeMonsterClass::Reset();

		if (RMGCallback != NULL) RMGCallback();

		Map.Reset_Iterator();
		CellClass *cptr = Map.Iterate();
		while (cptr != NULL) {
			cptr->Ramp = 0;
			cptr->Height = 4;
			cptr->ITType = ISOTILE_CLEAR;
			cptr->SubTile = 0;
			cptr->Overlay = OVERLAY_NONE;
			cptr->OverlayData = 0;
			cptr = Map.Iterate();
		}

		if (RMGCallback != NULL) RMGCallback();

		Update_Progress(15);

		Map.Compute_Zone_Connections();
		Map.Zone_Reset();
		Map.Reset_All_Subzones();

		Update_Progress(20);

		if (RMGCallback != NULL) RMGCallback();

		Scen->Clear_All_Waypoints();
		Cell c;
		c.Y = Map.PlayRect.Width / 2 + Map.PlayRect.Height / 2;
		c.X = c.Y + 1;
		Scen->Set_Waypoint(WAYPT_REINF, c);
		Scen->Set_Waypoint(Scen->Home, Scen->Get_Waypoint_Cell(WAYPT_REINF));
		Map[Scen->Get_Waypoint_Cell(Scen->Home)].IsWaypoint = true;
		Map.Set_Tactical_Position(Scen->Get_Waypoint_Coord(Scen->Home));

		Update_Progress(25);

		if (RMGCallback != NULL) RMGCallback();

		ScenarioInit++;

		if (theater != Scen->Theater) {
			Init_Theater(theater);
			Scen->Theater = theater;
		}

		Update_Progress(30);

		if (RMGCallback != NULL) RMGCallback();

		// Load the rules and the artwork of the theater.
		if (MapSeeder == NULL || theater != last || changed) {
			Rule->Initialize(*RuleINI);
			Scen->Read_Global_INI(*RuleINI);
		}

		Update_Progress(35);

		if (RMGCallback != NULL) RMGCallback();

		if (MapSeeder == NULL || theater != last || changed) {

			HouseClass *hptr;
			if (Houses.Count() == 0) {
				hptr = new HouseClass(HouseTypes[HOUSE_GOOD]);
				hptr->Read_INI(ini);
				hptr = new HouseClass(HouseTypes[HOUSE_BAD]);
				hptr->Read_INI(ini);
				hptr = new HouseClass(HouseTypes[HOUSE_NEUTRAL]);
				hptr->Read_INI(ini);
				hptr = new HouseClass(HouseTypes[HOUSE_MUTANT]);
				hptr->Read_INI(ini);
			}

			if (RMGCallback != NULL) RMGCallback();

			TerrainTypeClass::Init(Scen->Theater);
			IsometricTileTypeClass::Read_Control_File(Scen->Theater, true);

			OverlayTypeClass::Init(Scen->Theater);

			if (RMGCallback != NULL) RMGCallback();
			if (RMGCallback != NULL) RMGCallback();
			if (RMGCallback != NULL) RMGCallback();

			BuildingTypeClass::Init(Scen->Theater);

			if (RMGCallback != NULL) RMGCallback();

			AnimTypeClass::Init(Scen->Theater);

			if (RMGCallback != NULL) RMGCallback();

			SmudgeTypeClass::Init(Scen->Theater);

			if (RMGCallback != NULL) RMGCallback();

			IsometricTileTypeClass::Load_Tiles(0, 1);
		}
		LastTheater = Scen->Theater;
	}

	ScenarioInit--;
	Update_Progress(40);

	if (RMGCallback != NULL) RMGCallback();

	// Prepare the data of the generator.
	delete [] RMGCellData;

	RMGCellData = new MapRegionClass::CellData[MapCellStride * MapCellStride];

	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		Cell c = cptr->CellID;
		MapRegionClass::Get_Cell_Data(c).CellID = c;
		cptr->Height = CellHeight;
		cptr = Map.Iterate();
	}

	Update_Progress(45);

	if (RMGCallback != NULL) RMGCallback();

	MapRegionClass::Delete_All_Regions();

	SeededWaterAmount = 0;
	WorkingRegionID = 0;
	PlaceWaterfall = (float)Random_Fraction() < 0.25f;
	Map.Clear_Radar();
	Map.Set_Local_Dimensions(lsize);
	Map.Init_Radar();
	Map.Compute_Radar_Image();

	// Set the lighting, and add the triggers for the time of day and ion storms.
	Scen->AmbientLight = tod * 100.0;
	Scen->LevelLight = 1;

	if (SeedData.UseTransitions) {
		CCINIClass ini;
		switch (SeedData.Time) {
		case TIME_OF_DAY_MORNING: {
			CCFileClass file("MORNING.INI");
			ini.Load(file, false);
		} break;
		case TIME_OF_DAY_AFTERNOON: {
			CCFileClass file("DAY.INI");
			ini.Load(file, false);
		} break;
		case TIME_OF_DAY_DUSK: {
			CCFileClass file("DUSK.INI");
			ini.Load(file, false);
		} break;
		case TIME_OF_DAY_NIGHT: {
			CCFileClass file("NIGHT.INI");
			ini.Load(file, false);
		} break;
		}
		Scen->Read_Local_INI(ini);
		TriggerTypeClass::Read_All(ini);
		TagTypeClass::Read_All(ini);
	}

	if (SeedData.UseIonStorms) {
		CCFileClass file("ION.INI");
		CCINIClass ini;
		ini.Load(file, false);
		Rule->General(ini);
		char const * const LIGHTING = "Lighting";
		Scen->IonAmbientLight= (int) (100.0 * ini.Get_Float(LIGHTING, "IonAmbient", Scen->AmbientLight / 100.0));
		Scen->IonRedTint     = (int) (100.0 * ini.Get_Float(LIGHTING, "IonRed",  Scen->RedTint / 100.0));
		Scen->IonGreenTint   = (int) (100.0 * ini.Get_Float(LIGHTING, "IonGreen",Scen->GreenTint / 100.0));
		Scen->IonBlueTint    = (int) (100.0 * ini.Get_Float(LIGHTING, "IonBlue", Scen->BlueTint / 100.0));
		Scen->IonGroundLight = (int) (NORMAL_LIGHT * ini.Get_Float(LIGHTING, "IonGround", Scen->GroundLight / NORMAL_LIGHT));
		Scen->IonLevelLight  = (int) (NORMAL_LIGHT * ini.Get_Float(LIGHTING, "IonLevel", Scen->LevelLight / NORMAL_LIGHT));
		TriggerTypeClass::Read_All(ini);
		TagTypeClass::Read_All(ini);
	}

	Update_Progress(50);
	return(ScenarioState::Ok);
}


void MapGeneratorClass::Update_Progress(int percent_progress)
{
	if (Scen->IsReadingScenario) {
		// For random maps, SessionClass::Update_Progress divides by 2. Reading the scenario was the
		// first half.
		Session.Update_Progress(percent_progress + 99);
	} else {
		Progress.Set_Progress_Percent(0, percent_progress);
	}
}


void MapGeneratorClass::Seed_Water(void)
{
	WorkingRegionID++;

	bool river_seeded;
	bool lake_seeded;
	int i;
	int j;

	if (SeedData.Biome != BIOME_DESERT && SeedData.WaterAmount > 20) {
		i = 0;
		river_seeded = false;
		while (!river_seeded && i < 10) {
			if (SeedData.Biome <= BIOME_TUNDRA) {
				river_seeded = Seed_Arctic_River(Cell(0, 0), 0.0);
			} else {
				river_seeded = Seed_River(Cell(0, 0), 0.0, 0);
			}
			i++;
		}
		if (river_seeded) {
			WorkingRegionID++;
		}
	}

	j = 0;
	lake_seeded = false;
	while (!lake_seeded && j < 10) {
		if (SeedData.Biome <= BIOME_TUNDRA) {
			lake_seeded = Seed_Arctic_Lake(Cell(0, 0));
		} else {
			lake_seeded = Seed_Lake(Cell(0, 0));
		}
		j++;
	}
	if (lake_seeded) {
		WorkingRegionID++;
	}
}


void MapGeneratorClass::Clear_Region_Cells(int id, int new_id, int cell_height)
{
	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(cptr->Fetch_CellID());
		if (data.RegionID == id) {
			data.RegionID = new_id;
			data.CanExpand = false;
			cptr->ITType = ISOTILE_CLEAR;
			cptr->SubTile = 0;
			cptr->Height = cell_height == -1 ? CellHeight : cell_height;
		}
		cptr = Map.Iterate();
	}
}


/// <summary>
/// Pass Cell(0, 0) for a random place. For any other cell, call MapClass::Build_All_Shores
/// afterwards.
/// </summary>
bool MapGeneratorClass::Seed_Lake(const Cell & cell)
{
	bool success = true;

	// Share of the map that is covered with water if WaterAmount is 100.
	float ratios[BIOME_COUNT] = {
		0.40f,
		0.35f,
		0.35f,
		0.10f,
		0.30f,
	};

	int water_value = SeedData.WaterAmount;
	if (water_value != 0) {
		water_value = (int)(ratios[SeedData.Biome] * (double)LocalWidth * (double)LocalHeight * (double)water_value * 0.02 + 100.0);
	}

	int spread_limit = water_value - SeededWaterAmount;
	if (spread_limit <= 75) {
		return(false);
	}

	PriorityQueueClass<CellNode> queue(std::max((2 * spread_limit) + 2, 100));

	Map.Reset_Iterator();
	CellClass *iter = Map.Iterate();
	while (iter != NULL) {
		Set_Cell_Data_Spread(iter->Fetch_CellID(), 0);
		iter = Map.Iterate();
	}

	// Keep a random lake at least 2 cells away from other water.
	int grid_size = MapCellStride * MapCellStride;

	if (cell == Cell(0, 0)) {
		int i;
		for (i = 0; i < grid_size; i++) {
			MapRegionClass::Get_Cell_Data(i).Interior = false;
		}

		Clear_Region_Border(0, 2, -2);

		for (i = 0; i < grid_size; i++) {
			MapRegionClass::CellData &data = MapRegionClass::Get_Cell_Data(i);
			if (data.RegionID == 0 || data.RegionID == WorkingRegionID) {
				MapRegionClass::Get_Cell_Data(i).Interior = true;
			} else if (data.RegionID == -2) {
				data.RegionID = 0;
			}
		}
	} else {
		for (int i = 0; i < grid_size; i++) {
			MapRegionClass::Get_Cell_Data(i).Interior = true;
		}
	}

	// Pick the first cell. x goes to the right of the screen, and y goes down.
	int tries = 0;
	Cell seed_cell;
	if (cell == Cell(0, 0)) {
		while (true) {
			unsigned int x = Pick_Random_UInt(0, Map.PlayRect.Width - 1);
			unsigned int y = Pick_Random_UInt(0, Map.PlayRect.Height - 1);

			seed_cell = Cell(1, Map.PlayRect.Width) + Cell(x, -x) + Cell(y, y);

			if (++tries >= 200) {
				return(false);
			}

			if (MapRegionClass::CellData::Get_Region(seed_cell) == 0 && Map[seed_cell].Is_Tile_Clear() && MapRegionClass::Get_Cell_Data(seed_cell).Interior) {
				if (tries < 200) {
					break;
				}
				return(false);
			}
		}
	} else {
		seed_cell = cell;
	}

	// Add cells until the lake has its size.
	int seeded_count = 0;

	int max_spread = 76;
	if (spread_limit >= 76) {
		max_spread = spread_limit;
	}
	double scale = (double)(spread_limit / 6);
	double mean = (double)(spread_limit / 3);
	int spread_count = (int)Sample_Truncated_Normal(mean, scale, 75.0, (double)max_spread);

	queue.Clear();

	CellNode seed_node;
	seed_node.Element = seed_cell;
	seed_node.Score = 0.0f;
	Set_Cell_Data_Spread(seed_cell, WorkingRegionID);
	queue.Insert(seed_node);

	DynamicVectorClass<Cell> cells;
	cells.Set_Growth_Step(2000);

	std::optional<CellNode> node = queue.Extract_Min();
	if (spread_count > 0) {
		do {
			if (!node) {
				break;
			}
			if (!success) {
				break;
			}

			Set_Cell_Data_Region(node->Element, WorkingRegionID);

			CellClass *cellptr = &Map[node->Element];
			int tile_index = Pick_Random_UInt(0, 5);
			cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::WaterSet + tile_index);

			int subtile = Pick_Random_UInt(0, 3);
			cellptr->SubTile = subtile;

			cells.Add(cellptr->CellID);

			for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = FacingType(dir + FACING_90)) {
				Cell newcell = Adjacent_Cell(node->Element, dir);
				if (My_In_Radar(newcell)) {
					MapRegionClass::CellData &data = MapRegionClass::Get_Cell_Data(newcell);
					if (data.RegionID || data.SpreadID == WorkingRegionID || !Map[newcell].Is_Tile_Clear() || !data.Interior) {
						if (data.RegionID && data.RegionID != WorkingRegionID) {
							success = false;
						}
					} else {
						CellNode newnode;
						newnode.Element = newcell;
						newnode.Score = Get_Spread_Score(seed_cell, newcell, seeded_count);
						Set_Cell_Data_Spread(newcell, WorkingRegionID);
						queue.Insert(newnode);
					}
				}
			}

			seeded_count++;
			node = queue.Extract_Min();
		} while (seeded_count < spread_count);
	}

	// The cells that are still in the queue become water, too.
	std::optional<CellNode> remaining = queue.Extract_Min();
	while (remaining) {
		if (!success) {
			break;
		}

		CellClass *cellptr = &Map[remaining->Element];
		MapRegionClass::CellData &data = MapRegionClass::Get_Cell_Data(remaining->Element);
		if (!data.RegionID && cellptr->Is_Tile_Clear() && data.Interior) {
			int tile_index = Pick_Random_UInt(0, 5);
			cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::WaterSet + tile_index);

			int subtile = Pick_Random_UInt(0, 3);
			cellptr->SubTile = subtile;

			Set_Cell_Data_Region(remaining->Element, WorkingRegionID);
		} else {
			success = false;
		}

		remaining = queue.Extract_Min();
		seeded_count++;
	}

	if (success) {
		// Build the shores, unless the lake is too small.
		if (seeded_count <= 75 || seeded_count <= spread_count / 4) {
			success = false;
		} else {
			success = true;
			if (cell == Cell(0, 0)) {
				success = Map.Build_All_Shores(WorkingRegionID);
			}
			if (success && cell == Cell(0, 0)) {
				success = Grow_Region(WorkingRegionID, 1, Rect(0, 0, MAP_CELL_W, MAP_CELL_H), 0, 0);
				if (success) {
					if (SeedData.Biome == BIOME_MUTATED) {
						int swamp_count = Pick_Random_UInt(0, 2);

						for (int i = 0; i < swamp_count; i++) {
							Generate_Swamp(cells, seeded_count);
						}
					}
				}
			}
		}
	}


	if (success) {
		SeededWaterAmount += seeded_count;
		cells.Clear();
		return(true);
	}

	Clear_Region_Cells(WorkingRegionID, 0, -1);
	return(false);
}


/// <summary>
/// Turns a part of a lake into swamp.
/// </summary>
/// <param name="last">Number of cells in the lake.</param>
void MapGeneratorClass::Generate_Swamp(DynamicVectorClass<Cell> &cells, int last)
{
	Cell swamp_origin = CELL_NONE;
	int tries = 0;

	DebugString("Generating swamp\n");

	// Pick the first cell.
	while (swamp_origin == CELL_NONE) {
		Cell c = cells[Pick_Random_UInt(0, cells.Count() - 1)];
		if (!Map[c].Is_Tile_Swamp()) {
			swamp_origin = c;
		}

		tries++;
		if (tries >= 200) {
			break;
		}
	}

	if (swamp_origin == CELL_NONE) {
		return;
	}

	DynamicVectorClass<Cell> swamp_cells;
	swamp_cells.Set_Growth_Step(500);

	int max_spread = std::min(last / 2, 200);
	int min_spread = std::min(last / 8, 50);

	int spread_count = Pick_Random_UInt(min_spread, max_spread);
	PriorityQueueClass<CellNode> queue(std::max((2 * spread_count) + 2, 100));

	int marker_index = 1;
	CellNode seed_node;
	seed_node.Element = swamp_origin;
	seed_node.Score = 0;
	queue.Insert(seed_node);

	std::optional<CellNode> node = queue.Extract_Min();
	int spread_step = 0;
	while (spread_step < spread_count && node) {
		CellClass * cptr = &Map[node->Element];
		cptr->ITType = IsometricTileTypeClass::SwampTile;
		cptr->SubTile = 0;
		swamp_cells.Add(cptr->CellID);

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = FacingType(dir + FACING_90)) {
			Cell newcell = Adjacent_Cell(node->Element, dir);
			if (My_In_Radar(newcell)) {
				MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(newcell);
				CellClass * newcellptr = &Map[newcell];
				if (newcellptr->ITType >= IsometricTileTypeClass::WaterSet && newcellptr->ITType < IsometricTileTypeClass::WaterSet + WATER_COUNT) {
					CellNode newnode;
					newnode.Element = newcell;
					newnode.Score = Get_Spread_Score(swamp_origin, newcell, spread_step);
					data.SpreadID = WorkingRegionID;
					marker_index++;
					queue.Insert(newnode);
				}
			}
		}

		spread_step++;
		node = queue.Extract_Min();
	}

	int i;
	for (i = 0; i < swamp_cells.Count(); i++) {
		Map[swamp_cells[i]].Fixup_LAT();
	}

	// Place some of the special swamp tiles, each of them only once.
	DynamicVectorClass<unsigned short> swamp_tiles;

	for (i = 0; i < SWAMP_COUNT - 1; i++) {
		swamp_tiles.Add((unsigned short)(IsometricTileTypeClass::SwampTile + i + 1));
	}

	int patch_count = Pick_Random_UInt(1, 8);
	for (i = 0; i < patch_count; i++) {
		int patch_index = Pick_Random_UInt(0, swamp_tiles.Count() - 1);
		IsometricTileTypeClass * itype = IsometricTileTypes[swamp_tiles[patch_index]];
		int width = itype->Width;
		int height = itype->Height;

		Cell patch_cell = CELL_NONE;
		int patch_tries = 0;
		while (patch_cell == CELL_NONE) {
			Cell base = swamp_cells[Pick_Random_UInt(0, swamp_cells.Count() - 1)];
			patch_cell = base;
			for (int y = 0; y < height; y++) {
				for (int x = 0; x < width; x++) {
					if (Map[base + Cell(x, y)].ITType != IsometricTileTypeClass::SwampTile) {
						patch_cell = CELL_NONE;
					}
				}
			}

			patch_tries++;
			if (patch_tries >= 200) {
				break;
			}
		}

		if (patch_cell == CELL_NONE) {
			break;
		}

		for (int y = 0; y < height; y++) {
			char subtile = width * y;
			for (int x = 0; x < width; x++) {
				Cell c = patch_cell + Cell(x, y);
				Map[c].ITType = (IsometricTileType)swamp_tiles[patch_index];
				Map[c].SubTile = subtile + x;
			}
		}

		swamp_tiles.Delete_Index(patch_index);
	}

	int foliage_count = Pick_Random_UInt(0, 4);
	for (i = 0; i < foliage_count; i++) {
		Cell c = swamp_cells[Pick_Random_UInt(0, swamp_cells.Count() - 1)];
		if (Map[c].Cell_Terrain(false) == NULL) {
			char terrain_name[8];
			int terrain_index = Pick_Random_UInt(1, 5);
			sprintf(terrain_name, "FONA0%d", terrain_index);
			new TerrainClass(TerrainTypes[TerrainTypeClass::From_Name(terrain_name)], c);
		}
	}

	DebugString("Swamp heap size:?? -- Marker Index:%d\n", marker_index);
}


bool MapGeneratorClass::Seed_Arctic_Lake(const Cell & cell)
{
	float ratios[BIOME_COUNT] = {
		0.40f,
		0.35f,
		0.35f,
		0.10f,
		0.30f,
	};

	int water_value;
	if (SeedData.WaterAmount == 0) {
		water_value = 0;
	} else {
		water_value = (int)(ratios[SeedData.Biome] * (double)LocalWidth * (double)LocalHeight * (double)SeedData.WaterAmount * 0.02 + 100.0);
	}

	int spread_limit = water_value - SeededWaterAmount;
	IsometricTileType ice1 = IsometricTileTypeClass::Ice1Set;
	if (spread_limit <= 0) {
		return(false);
	}

	PriorityQueueClass<CellNode> queue(std::max((2 * spread_limit) + 2, 100));

	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		Set_Cell_Data_Spread(cptr->Fetch_CellID(), 0);
		cptr = Map.Iterate();
	}

	Cell seed_cell;
	if (cell == Cell(0, 0)) {
		int tries = 0;
		while (true) {
			unsigned int x = Pick_Random_UInt(0, Map.PlayRect.Width - 1);
			unsigned int y = Pick_Random_UInt(0, Map.PlayRect.Height - 1);

			seed_cell = Cell(1, Map.PlayRect.Width) + Cell(x, -x) + Cell(y, y);

			tries++;
			if (tries >= 200) {
				return(false);
			}

			if (MapRegionClass::CellData::Get_Region(seed_cell) == 0 && Map[seed_cell].Is_Tile_Clear()) {
				if (tries < 200) {
					break;
				}
				return(false);
			}
		}
	} else {
		seed_cell = cell;
	}

	// Add cells until the lake has its size.
	bool success = true;
	int seeded_count = 0;

	int max_spread = std::max(spread_limit, 76);
	double scale = (double)(spread_limit / 6);
	double mean = (double)(spread_limit / 4);

	int spread_count = (int)Sample_Truncated_Normal(mean, scale, 75.0, (double)max_spread);

	queue.Clear();

	CellNode seed_node;
	seed_node.Element = seed_cell;
	seed_node.Score = 0.0f;
	Set_Cell_Data_Spread(seed_cell, WorkingRegionID);
	queue.Insert(seed_node);

	std::optional<CellNode> node = queue.Extract_Min();

	DynamicVectorClass<Cell> *ice_cells = new DynamicVectorClass<Cell>();
	ice_cells->Set_Growth_Step(spread_count + 1);

	while (seeded_count < spread_count && node) {
		Set_Cell_Data_Region(node->Element, WorkingRegionID);

		CellClass *node_cellptr = &Map[node->Element];
		node_cellptr->ITType = ice1;
		node_cellptr->SubTile = 0;
		node_cellptr->IsIceGrowthAllowed = true;
		ice_cells->Add(node_cellptr->Fetch_CellID());

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = FacingType(dir + FACING_90)) {
			Cell newcell = Adjacent_Cell(node->Element, dir);

			if (My_In_Radar(newcell)) {

				if (RMGCellData != NULL) {
					MapRegionClass::CellData &data = MapRegionClass::Get_Cell_Data(newcell);
					if (!data.RegionID && data.SpreadID != WorkingRegionID) {
						CellClass *newcellptr = &Map[newcell];
						if (newcellptr->Is_Tile_Clear()) {
							CellNode newnode;
							newnode.Element = newcell;
							newnode.Score = Get_Spread_Score(seed_cell, newcell, seeded_count);
							Set_Cell_Data_Spread(newcell, WorkingRegionID);
							queue.Insert(newnode);
						}
					}
				}
			}
		}

		seeded_count++;
		node = queue.Extract_Min();
	}

	std::optional<CellNode> remaining = queue.Extract_Min();
	while (remaining) {
		if (!success) {
			break;
		}

		MapRegionClass::CellData &data = MapRegionClass::Get_Cell_Data(remaining->Element);
		if (data.RegionID || !Map[remaining->Element].Is_Tile_Clear()) {
			success = false;
		} else {
			CellClass *cellptr = &Map[remaining->Element];
			cellptr->ITType = IsometricTileTypeClass::Ice1Set;
			cellptr->SubTile = 0;
			cellptr->IsIceGrowthAllowed = true;
			data.RegionID = WorkingRegionID;
			//ice_cells->Add(cellptr->Fetch_CellID());
			ice_cells->Add(cellptr->CellID);
		}

		remaining = queue.Extract_Min();
		seeded_count++;
	}

	// Add patches of the other two ice tiles.
	Seed_Ice(*ice_cells, (IsometricTileType)(IsometricTileTypeClass::Ice1Set + ICE_CRACKED));
	Seed_Ice(*ice_cells, (IsometricTileType)(IsometricTileTypeClass::Ice1Set + ICE_EDGE));

	delete ice_cells;

	if (success) {
		SeededWaterAmount += seeded_count;
		return(true);
	}

	Clear_Region_Cells(WorkingRegionID, 0, -1);
	return(false);
}


// Places up to 15 patches of the tile last on the ice in cells.
void MapGeneratorClass::Seed_Ice(DynamicVectorClass<Cell> & cells, IsometricTileType last)
{
	double rand_scale = last == IsometricTileTypeClass::Ice1Set + ICE_CRACKED ? ICE_CRACKED - 1 : 1;

	int seed_count = Pick_Random_UInt(0, 15);

	PriorityQueueClass<CellNode> queue(std::max(cells.Count() * 2, 64));

	for (int i = cells.Count() - 1; i >= 0; i--) {
		MapRegionClass::Get_Cell_Data(cells[i]).Iced = false;
	}

	while (seed_count > 0) {
		int spread_step = 0;
		int spread_limit = std::max(4, cells.Count() / 20);
		int spread_count = Pick_Random_UInt(3, spread_limit);
		queue.Clear();

		int seed_index = Pick_Random_UInt(0, cells.Count() - 1);
		Cell seed_cell = cells[seed_index];
		CellNode seed_node;
		seed_node.Element = seed_cell;
		seed_node.Score = 0.0f;

		MapRegionClass::Get_Cell_Data(seed_cell).Iced = true;
		queue.Insert(seed_node);

		std::optional<CellNode> node = queue.Extract_Min();
		while (spread_step < spread_count && node) {
			Map[node->Element].ITType = (IsometricTileType)last;

			for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = FacingType(dir + FACING_90)) {
				Cell newcell = Adjacent_Cell(node->Element, dir);
				if (My_In_Radar(newcell)) {
					CellClass * newcellptr = &Map[newcell];
					MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(newcell);
					if (newcellptr->Is_Tile_Ice() && !data.Iced) {
						CellNode newnode;
						newnode.Element = newcell;
						newnode.Score = Get_Ice_Score(seed_cell, newcell, rand_scale);
						data.Iced = true;
						queue.Insert(newnode);
					}
				}
			}

			spread_step++;
			node = queue.Extract_Min();
		}

		seed_count--;
	}


}


double MapGeneratorClass::Get_Ice_Score(const Cell & cell1, const Cell & cell2, double random_range) const
{
	int x = cell1.X - cell2.X;
	int y = cell1.Y - cell2.Y;
	double dist = std::sqrt(x * x + y * y);
	return(RMG_RANDOM_DOUBLE(random_range) + dist);
}


int MapGeneratorClass::Get_Target_Water_Amount(void)
{
	float ratios[BIOME_COUNT] = {
		0.40,
		0.35,
		0.35,
		0.10,
		0.30,
	};

	if (SeedData.WaterAmount == 0) {
		return(0);
	}
	return(ratios[SeedData.Biome] * 0.02 * SeedData.WaterAmount * LocalWidth * LocalHeight + 100.0);
}


double MapGeneratorClass::Get_Spread_Score(const Cell & cell1, const Cell & cell2, int spread_step) const
{
	static const float scale = 0.5;
	static const float _random_range = 10.0f;
	static const float _step_weight = 0.02f;

	int x = cell1.X - cell2.X;
	int y = cell1.Y - cell2.Y;
	float dist = std::sqrt(x * x + y * y);

	float random_value = _random_range * (float)Random_Fraction();
	float step_term = (spread_step * _step_weight);
	float dist_term = (dist * scale);

	return(random_value + dist_term - step_term);
}


/// <summary>
/// Pass Cell(0, 0) for a river that starts at a random edge of the map.
/// </summary>
/// <param name="start_angle">In radians. Only used with a cell.</param>
bool MapGeneratorClass::Seed_River(const Cell & cell, double start_angle, bool is_branch)
{
	bool orig_subcall = is_branch;
	bool success = true;
	int waterfall_count = 0;

	Cell seed_cell;
	double angle;

	if (cell == Cell(0, 0)) {
		Cell corner(1, Map.PlayRect.Width);
		Cell far_corner = corner + Cell(Map.PlayRect.Width, -Map.PlayRect.Width) + Cell(Map.PlayRect.Height, Map.PlayRect.Height) + Cell(-2, 0);

		int dir4 = (int)Pick_Random_UInt(0, 3);
		int x = (int)Pick_Random_UInt(0, Map.PlayRect.Width - 1);
		int y = (int)Pick_Random_UInt(0, Map.PlayRect.Height - 1);

		Cell candidates[4];
		candidates[0] = corner + Cell(x, -x);
		candidates[1] = far_corner - Cell(y, y);
		candidates[2] = far_corner - Cell(x, -x);
		candidates[3] = corner + Cell(y, y);

		double base_angle = DEG_TO_RAD(315) - (double)dir4 * M_PI_2;

		seed_cell = candidates[dir4];
		angle = Sample_Truncated_Normal(base_angle, DEG_TO_RAD(30),
				base_angle - M_PI_4, base_angle + M_PI_4);
	} else {
		seed_cell = cell;
		angle = start_angle;
	}

	if (!My_In_Radar(seed_cell)) {
		return(false);
	}

	int seeded_count = 0;

	// Pick a width. The river must have at least length steps before a waterfall.
	double width_d = (double)SeedData.WaterAmount * 0.07;
	if (1.0 > width_d) {
		width_d = 1.0;
	}
	int width_top = (int)width_d;
	double width = (double)Pick_Random_UInt(1, width_top);
	int half = (int)width / 2;
	double width_hi = (double)half + width;
	double width_lo = width - (double)half;

	int length = (int)Pick_Random_UInt(35, 125);

	double cur_angle = angle;
	double cur_x = (double)seed_cell.X + 0.5;
	double cur_y = (double)seed_cell.Y + 0.5;
	double angle_hi = angle + M_PI_2;
	double angle_lo = angle - M_PI_2;

	double stop_roll = 1.0;
	while (My_In_Radar(Cell((int)cur_x, (int)cur_y)) && success) {

		// (step_x, step_y) goes across the river. The river itself moves by (step_y, -step_x).
		double step_y = DetMath::cos(cur_angle);
		double step_x = DetMath::sin(cur_angle);

		int span = (int)(width + 0.5);
		bool x_run = true;
		bool y_run = true;
		bool any_x = true;
		bool any_y = true;

		double offset_x = (double)(span - 1) * step_x * 0.5;
		double px = cur_x - offset_x;
		double offset_y = (double)(span - 1) * step_y * 0.5;
		double py = cur_y - offset_y;

		// Place one row of water across the river.
		if (span > 0) {
			int i = span;
			Cell pcell;
			while (true) {
				if (My_In_Radar(Cell((int)px, (int)py))) {
					pcell = Cell((int)px, (int)py);
					if (Get_Cell_Data_Region(pcell) == 0
							&& Map[pcell].Is_Tile_Clear()
							|| Get_Cell_Data_Region(pcell) == WorkingRegionID) {

						Set_Cell_Data_Region(pcell, WorkingRegionID);
						CellClass * cellptr = &Map[Cell((int)px, (int)py)];
						int tile_index = Pick_Random_UInt(0, 5);
						cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::WaterSet + tile_index);
						int subtile = Pick_Random_UInt(0, 3);
						cellptr->SubTile = subtile;
					} else {
						success = false;
					}
				}

				if ((unsigned int)(int)(px + step_x) != (unsigned int)(int)px) {
					x_run = false;
					any_x = false;
				} else {
					x_run = any_x;
				}
				if ((unsigned int)(int)(py + step_y) != (unsigned int)(int)py) {
					any_y = false;
				}

				px += step_x;
				py += step_y;
				i--;
				if (i == 0) {
					y_run = any_y;
					break;
				}
			}
		}

		// Place a waterfall if the row is parallel to an edge of the cells.
		if (fabs(step_y) > fabs(step_x)) {
			y_run = false;
		} else {
			x_run = false;
		}

		if (!is_branch && (x_run || y_run) && waterfall_count < 1
				&& (double)abs((int)(cur_angle - angle)) < M_PI_4) {

			if (PlaceWaterfall) {
				if (seeded_count > length) {
					int type;
					if (x_run) {
						type = (step_y > 0.0) ? 2 : 6;
					} else {
						type = (step_x > 0.0) ? 0 : 4;
					}

					bool placed = false;
					Cell from((int)(px - step_x), (int)(py - step_y));
					Cell to((int)(cur_x - offset_x), (int)(cur_y - offset_y));
					Place_Waterfall(WorkingRegionID, to, from, type, placed, cur_x, cur_y);
					if (placed) {
						WorkingRegionID++;
						waterfall_count++;
					}
				}
			}
		}

		cur_x += step_y;
		cur_y -= step_x;

		// Start a branch. A river has one at most.
		if (Random_Fraction() < 0.01) {
			if (success) {
				if (!is_branch && waterfall_count == 0) {
					is_branch = true;
					double branch_base = cur_angle + M_PI_2;
					double branch_angle = Sample_Truncated_Normal(branch_base, DEG_TO_RAD(30),
							cur_angle + DEG_TO_RAD(30), cur_angle + DEG_TO_RAD(150));

					Cell branch_cell((int)px, (int)py);
					success = Seed_River(branch_cell, branch_angle, true);
				}
			}
		}

		// Change the direction and the width a little.
		if (seeded_count > 5) {
			double delta_angle = Sample_Truncated_Normal(0.0, DEG_TO_RAD(18),
					angle_lo - cur_angle, angle_hi - cur_angle);
			cur_angle += delta_angle;
		}

		if (half > 0) {
			double delta_width = Sample_Truncated_Normal(0.0, 0.5,
					width_lo - width, width_hi - width);
			width += delta_width;
		}

		stop_roll = Random_Fraction();
		seeded_count++;
		if (stop_roll < 0.005) {
			break;
		}
	}

	if (seeded_count < 40) {
		success = false;
	}

	// A river that ended by chance flows into a lake.
	if (stop_roll < 0.005) {
		if (My_In_Radar(Cell((int)cur_x, (int)cur_y)) && success) {
			if (!Seed_Lake(Cell((int)cur_x, (int)cur_y))) {
				success = false;
			}
		}
	}

	if (!orig_subcall && success) {
		success = Map.Build_All_Shores(WorkingRegionID);
	}

	// Put most rivers into a valley by raising all other land.
	bool raised = false;

	if (waterfall_count == 0 && success && CellHeight == 4 && !orig_subcall) {

		if (Random_Fraction() < 0.7 && SeedData.Biome != BIOME_TUNDRA) {

			Rect bounds(0, 0, MAP_CELL_W, MAP_CELL_H);
			if (Grow_Water_Region(WorkingRegionID, 0.01f, bounds, seed_cell, true)) {
				success = Grow_Region(WorkingRegionID, 6, Rect(0, 0, MAP_CELL_W, MAP_CELL_H), 0, 0);
				if (success) {
					int region_id = WorkingRegionID;
					Map.Reset_Iterator();
					CellClass * cptr = Map.Iterate();
					while (cptr != NULL) {
						Cell c = cptr->CellID;
						int rid = Get_Cell_Data_Region(c);
						if (rid != region_id) {
							cptr->Height += 4;
						}
						cptr = Map.Iterate();
					}
					raised = true;
				}
			} else {
				success = false;
			}
		}
	}

	if (!orig_subcall && success && waterfall_count == 0) {
		if (!raised) {
			success = Grow_Region(WorkingRegionID, 2, Rect(0, 0, MAP_CELL_W, MAP_CELL_H), 0, 0);
		}
	} else if (waterfall_count > 0) {
		if (success) {
			success = Grow_Region(WorkingRegionID, 2, Rect(0, 0, MAP_CELL_W, MAP_CELL_H), 1, CellHeight);
		}
	}

	if (success) {
		if (raised) {
			CellHeight += 4;
		}
		SeededWaterAmount += seeded_count;
		return(true);
	}

	Clear_Region_Cells(WorkingRegionID, 0, -1);

	// The part above the waterfall has the ID before this one.
	if (waterfall_count > 0) {
		Clear_Region_Cells(WorkingRegionID - 1, 0, -1);
	}

	return(false);
}


// Works like Seed_River, but places ice and has no waterfalls.
bool MapGeneratorClass::Seed_Arctic_River(const Cell & cell, double start_angle)
{
	bool success = true;

	Cell seed_cell;
	double angle;

	if (cell == Cell(0, 0)) {
		Cell corner(1, Map.PlayRect.Width);
		Cell far_corner = corner + Cell(Map.PlayRect.Width, -Map.PlayRect.Width) + Cell(Map.PlayRect.Height, Map.PlayRect.Height) + Cell(-2, 0);

		int dir4 = (int)Pick_Random_UInt(0, 3);
		int x = (int)Pick_Random_UInt(0, Map.PlayRect.Width - 1);
		int y = (int)Pick_Random_UInt(0, Map.PlayRect.Height - 1);

		Cell candidates[4];
		candidates[0] = corner + Cell(x, -x);
		candidates[1] = far_corner - Cell(y, y);
		candidates[2] = far_corner - Cell(x, -x);
		candidates[3] = corner + Cell(y, y);

		double base_angle = DEG_TO_RAD(315) - (double)dir4 * M_PI_2;

		seed_cell = candidates[dir4];
		angle = Sample_Truncated_Normal(base_angle, DEG_TO_RAD(60),
				base_angle - M_PI_2, base_angle + M_PI_2);
	} else {
		seed_cell = cell;
		angle = start_angle;
	}

	if (!My_In_Radar(seed_cell)) {
		return(false);
	}

	int seeded_count = 0;

	// The length is the width of the river here.
	double length_d = (double)SeedData.WaterAmount * 0.09;
	if (4.0 > length_d) {
		length_d = 4.0;
	}
	int length_top = (int)length_d;
	double length = (double)Pick_Random_UInt(3, length_top);
	int half = (int)length / 2;

	double cur_angle = angle;
	double length_hi = length + (double)half;
	double length_lo = length - (double)half;
	double cur_x = (double)seed_cell.X + 0.5;
	double cur_y = (double)seed_cell.Y + 0.5;
	double angle_hi = angle + M_PI_2;
	double angle_lo = angle - M_PI_2;

	double stop_roll = 1.0;

	DynamicVectorClass<Cell> *ice_cells = new DynamicVectorClass<Cell>();
	ice_cells->Set_Growth_Step(5000);

	while (My_In_Radar(Cell((int)cur_x, (int)cur_y)) && success) {

		double step_y = DetMath::cos(cur_angle);
		double step_x = DetMath::sin(cur_angle);

		int span = (int)(length + 0.5);
		double px = cur_x - step_x * (double)(span - 1) * 0.5;
		double py = cur_y - step_y * (double)(span - 1) * 0.5;

		for (int i = span; i > 0; i--) {
			if (My_In_Radar(Cell((int)px, (int)py))) {
				if (RMGCellData != NULL) {
					MapRegionClass::Get_Cell_Data(Cell((int)px, (int)py)).RegionID = WorkingRegionID;
				}

				CellClass *cellptr = &Map[Cell((int)px, (int)py)];
				Cell id = cellptr->CellID;
				cellptr->ITType = IsometricTileTypeClass::Ice1Set;
				cellptr->SubTile = 0;
				ice_cells->Add(id);
			}

			px += step_x;
			py += step_y;
		}

		cur_x += step_y;
		cur_y -= step_x;

		if (Random_Fraction() < 0.01) {
			double branch_base = cur_angle + M_PI_2;
			double branch_angle = Sample_Truncated_Normal(branch_base, DEG_TO_RAD(30),
					cur_angle + DEG_TO_RAD(30), cur_angle + DEG_TO_RAD(150));

			Cell branch_cell((int)px, (int)py);
			success = Seed_Arctic_River(branch_cell, branch_angle);
		}

		double delta_angle = Sample_Truncated_Normal(0.0, DEG_TO_RAD(18),
				angle_lo - cur_angle, angle_hi - cur_angle);
		cur_angle += delta_angle;

		if (half > 0) {
			double delta_len = Sample_Truncated_Normal(0.0, 0.5,
					length_lo - length, length_hi - length);
			length += delta_len;
		}

		stop_roll = Random_Fraction();
		seeded_count++;
		if (stop_roll < 0.005) {
			break;
		}
	}

	if (seeded_count < 40) {
		success = false;
	}

	if (stop_roll < 0.005) {
		if (My_In_Radar(Cell((int)cur_x, (int)cur_y)) && success) {
			Seed_Arctic_Lake(Cell((int)cur_x, (int)cur_y));
		}
	}

	if (success) {
		Seed_Ice(*ice_cells, (IsometricTileType)(IsometricTileTypeClass::Ice1Set + ICE_CRACKED));
		Seed_Ice(*ice_cells, (IsometricTileType)(IsometricTileTypeClass::Ice1Set + ICE_EDGE));
	}

	delete ice_cells;

	if (success) {
		SeededWaterAmount += seeded_count;
		return(true);
	}

	Clear_Region_Cells(WorkingRegionID, 0, -1);
	return(false);
}


void MapGeneratorClass::Set_Height_Of_ID(int id, char cell_height)
{
	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		int rid = Get_Cell_Data_Region(cptr->Fetch_CellID());
		if (rid == id) {
			cptr->Height = cell_height;
		}
		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Increase_Height_Of_ID(int id, char cell_height)
{
	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		int rid = Get_Cell_Data_Region(cptr->Fetch_CellID());
		if (rid == id) {
			cptr->Height += cell_height;
		}
		cptr = Map.Iterate();
	}
}


/// <summary>
/// Returns true even if there was no room for the waterfall. Check placed.
/// </summary>
/// <param name="cell1">One end of the last row of the river. cell2 is the other end.</param>
/// <param name="direction">FACING_N, FACING_E, FACING_S or FACING_W.</param>
/// <param name="head_x">Moved to the other side of the waterfall, like head_y.</param>
bool MapGeneratorClass::Place_Waterfall(int region_id, Cell const & cell1, Cell const & cell2, int direction, bool & placed, double & head_x, double & head_y)
{
	placed = false;

	// This area has to be free.
	int pre_x = 0;
	int pre_y = 0;
	int pre_w = 0;
	int pre_h = 0;

	// The 4 cells of water above the waterfall.
	int seed_x = 0;
	int seed_y = 0;
	int seed_w = 0;
	int seed_h = 0;

	// The 8 cells of water below it.
	int patch_x = 0;
	int patch_y = 0;
	int patch_w = 0;
	int patch_h = 0;

	Rect bounds_rect(0, 0, 0, 0);
	Cell center(0, 0);

	// Find the areas. The bounds contain everything above the waterfall.
	switch (direction) {
		case FACING_N: {
			int dx = cell2.X - cell1.X;
			int width = dx + 1;
			pre_x = cell1.X - 2;
			pre_y = cell1.Y - 12;
			pre_w = dx + 5;
			pre_h = 12;

			seed_x = cell1.X;
			seed_y = cell1.Y - 4;
			seed_w = width;
			seed_h = 4;

			patch_x = cell1.X;
			patch_y = cell1.Y - 12;
			patch_w = width;
			patch_h = 8;

			bounds_rect = Rect(0, seed_y, MAP_CELL_W, MAP_CELL_H - seed_y);
			center = Cell(cell1.X, seed_y);
			break;
		}
		case FACING_S: {
			int dx = cell1.X - cell2.X;
			int width = dx + 1;
			pre_x = cell2.X - 2;
			pre_y = cell2.Y + 1;
			pre_w = dx + 5;
			pre_h = 12;

			seed_x = cell2.X;
			seed_y = cell2.Y + 1;
			seed_w = width;
			seed_h = 4;

			patch_x = cell2.X;
			patch_y = cell2.Y + 5;
			patch_w = width;
			patch_h = 8;

			bounds_rect = Rect(0, 0, MAP_CELL_W, patch_y - 1);
			center = Cell(cell2.X, cell2.Y + 1);
			break;
		}
		case FACING_E: {
			int dy = cell2.Y - cell1.Y;
			int width = dy + 1;
			pre_x = cell1.X + 1;
			pre_y = cell1.Y - 2;
			pre_w = 12;
			pre_h = dy + 5;

			seed_x = cell1.X + 1;
			seed_y = cell1.Y;
			seed_w = 4;
			seed_h = width;

			patch_x = cell1.X + 5;
			patch_y = cell1.Y;
			patch_w = 8;
			patch_h = width;

			bounds_rect = Rect(0, 0, patch_x - 1, MAP_CELL_H);
			center = Cell(cell1.X + 5, cell1.Y);
			break;
		}
		case FACING_W: {
			int dy = cell1.Y - cell2.Y;
			int width = dy + 1;
			pre_x = cell2.X - 12;
			pre_y = cell2.Y - 2;
			pre_w = 12;
			pre_h = dy + 5;

			seed_x = cell2.X - 4;
			seed_y = cell2.Y;
			seed_w = 4;
			seed_h = width;

			patch_x = cell2.X - 12;
			patch_y = cell2.Y;
			patch_w = 8;
			patch_h = width;

			bounds_rect = Rect(seed_x, 0, MAP_CELL_W - seed_x, MAP_CELL_H);
			center = Cell(seed_x, cell2.Y);
			break;
		}
		default:
			break;
	}

	int yy;
	int xx;

	// Check the area, and place the upper water.
	for (yy = pre_y; yy < pre_y + pre_h; yy++) {
		for (xx = pre_x; xx < pre_x + pre_w; xx++) {
			if (My_In_Radar(Cell(xx, yy))) {
				if (Get_Cell_Data_Region(Cell(xx, yy)) != 0) {
					return(true);
				}

				if (!Map[Cell(xx, yy)].Is_Tile_Clear()) {
					return(true);
				}
			}
		}
	}

	for (yy = seed_y; yy < seed_y + seed_h; yy++) {
		for (xx = seed_x; xx < seed_x + seed_w; xx++) {
			if (My_In_Radar(Cell(xx, yy))) {
				int tile_index = Pick_Random_UInt(0, 5);
				Map[Cell(xx, yy)].ITType = (IsometricTileType)(IsometricTileTypeClass::WaterSet + tile_index);

				int subtile = Pick_Random_UInt(0, 3);
				Map[Cell(xx, yy)].SubTile = subtile;

				Set_Cell_Data_Region(Cell(xx, yy), region_id);
			}
		}
	}

	// Raise the river and the land around it by one cliff.
	bool success = Grow_Water_Region(WorkingRegionID, 0.003f, bounds_rect, center, false);
	if (success) {
		success = Map.Build_All_Shores(WorkingRegionID);
		if (success) {
			success = Grow_Region(WorkingRegionID, 2, bounds_rect, 0, 0);
			if (success) {
				int region = WorkingRegionID;
				Map.Reset_Iterator();
				CellClass * cptr = Map.Iterate();
				while (cptr != NULL) {
					Cell c = cptr->CellID;
					int other_region = Get_Cell_Data_Region(c);
					if (other_region == region) {
						cptr->Height += 4;
					}
					cptr = Map.Iterate();
				}

				// Place the lower water.
				for (yy = patch_y; yy < patch_y + patch_h; yy++) {
					for (xx = patch_x; xx < patch_x + patch_w; xx++) {
						if (My_In_Radar(Cell(xx, yy))) {
							int tile_index = Pick_Random_UInt(0, 5);
							Map[Cell(xx, yy)].ITType = (IsometricTileType)(IsometricTileTypeClass::WaterSet + tile_index);

							int subtile = Pick_Random_UInt(0, 3);
							Map[Cell(xx, yy)].SubTile = subtile;

							Set_Cell_Data_Region(Cell(xx, yy), region_id);
						}
					}
				}

				// Place the tiles of the waterfall. The first and the last tile of a set are the
				// ends. The second is 1 cell wide, and the third is 2 cells wide.
				bool place_ok = true;
				IsometricTileType tile = ISOTILE_CLEAR;

				switch (direction) {
					case FACING_E: {
						Cell base(patch_x, patch_y + patch_h);
						int height = Map[base + Cell(2, 0)].Height;

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallEast];
						Map.Set_Cursor_Pos(base);
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallEast + WATERFALL_EAST_COUNT - 1];
						Map.Set_Cursor_Pos(base - Cell(0, patch_h + 2));
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Cell top = base + Cell(0, 2);
						Cell bottom = base - Cell(0, patch_h + 3);

						if (My_In_Radar(top)) {
							Map[top].ITType = ISOTILE_NONE;
							Map[top].Height += 4;
							Map[top].SubTile = 0;
							Set_Cell_Data_Region(top, WorkingRegionID);
						}

						if (My_In_Radar(bottom)) {
							Map[bottom].ITType = ISOTILE_NONE;
							Map[bottom].Height += 4;
							Map[bottom].SubTile = 0;
							Set_Cell_Data_Region(bottom, WorkingRegionID);
						}

						int seg = 0;
						int remaining = patch_h;
						while (seg < patch_h) {
							if (remaining % 2) {
								Map.Set_Cursor_Pos(base - Cell(0, seg + 1));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallEast + 1];
								seg++;
								remaining--;
							} else {
								Map.Set_Cursor_Pos(base - Cell(0, seg + 2));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallEast + 2];
								seg += 2;
								remaining -= 2;
							}
							Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);
						}
						break;
					}

					case FACING_W: {
						Cell base(seed_x - 2, patch_y + patch_h);
						int height = Map[base - Cell(2, 0)].Height;

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallWest];
						Map.Set_Cursor_Pos(base);
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallWest + WATERFALL_WEST_COUNT - 1];
						Map.Set_Cursor_Pos(base - Cell(0, patch_h + 2));
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Map[base - Cell(0, 1)].ITType = ISOTILE_NONE;
						Map[base + Cell(0, patch_w + 2)].ITType = ISOTILE_NONE;

						for (int i = 0; i < patch_h + 2; i++) {
							Map[base - Cell(0, i)].Height -= 4;
						}

						Cell top = base + Cell(1, 2);
						Cell bottom = base - Cell(-1, patch_h + 3);

						if (My_In_Radar(top)) {
							Map[top].ITType = ISOTILE_NONE;
							Map[top].Height += 4;
							Map[top].SubTile = 0;
							Set_Cell_Data_Region(top, WorkingRegionID);
						}

						if (My_In_Radar(bottom)) {
							Map[bottom].ITType = ISOTILE_NONE;
							Map[bottom].Height += 4;
							Map[bottom].SubTile = 0;
							Set_Cell_Data_Region(bottom, WorkingRegionID);
						}

						int seg = 0;
						int remaining = patch_h;
						while (seg < patch_h) {
							if (remaining % 2) {
								Map.Set_Cursor_Pos(base - Cell(-1, seg + 1));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallWest + 1];
								seg++;
								remaining--;
							} else {
								Map.Set_Cursor_Pos(base - Cell(-1, seg + 2));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallWest + 2];
								seg += 2;
								remaining -= 2;
							}
							Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);
						}
						break;
					}

					case FACING_S: {
						Cell base(patch_x - 2, patch_y);
						int height = Map[base + Cell(0, 2)].Height;

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallSouth];
						Map.Set_Cursor_Pos(base);
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallSouth + WATERFALL_SOUTH_COUNT - 1];
						Map.Set_Cursor_Pos(base + Cell(patch_w + 2, 0));
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Cell left = base - Cell(1, 0);
						Cell right = base + Cell(patch_w + 4, 0);

						if (My_In_Radar(left)) {
							Map[left].ITType = ISOTILE_NONE;
							Map[left].Height += 4;
							Map[left].SubTile = 0;
							Set_Cell_Data_Region(left, WorkingRegionID);
						}

						if (My_In_Radar(right)) {
							Map[right].ITType = ISOTILE_NONE;
							Map[right].Height += 4;
							Map[right].SubTile = 0;
							Set_Cell_Data_Region(right, WorkingRegionID);
						}

						int seg = 0;
						int remaining = patch_w;
						while (seg < patch_w) {
							if (remaining % 2) {
								Map.Set_Cursor_Pos(base + Cell(seg + 2, 0));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallSouth + 1];
								seg++;
								remaining--;
							} else {
								Map.Set_Cursor_Pos(base + Cell(seg + 2, 0));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallSouth + 2];
								seg += 2;
								remaining -= 2;
							}
							Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);
						}
						break;
					}

					case FACING_N: {
						Cell base(seed_x - 2, seed_y - 2);
						int height = Map[base - Cell(0, 2)].Height;

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallNorth];
						Map.Set_Cursor_Pos(base);
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallNorth + WATERFALL_NORTH_COUNT - 1];
						Map.Set_Cursor_Pos(base + Cell(patch_w + 2, 0));
						Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);

						Map[base + Cell(1, 0)].ITType = ISOTILE_NONE;
						Map[base + Cell(patch_w + 2, 0)].ITType = ISOTILE_NONE;

						for (int i = 0; i < patch_w + 2; i++) {
							Map[base + Cell(i + 1, 0)].Height -= 4;
						}

						Cell left = base + Cell(-1, 1);
						Cell right = base + Cell(patch_w + 4, 1);

						if (My_In_Radar(left)) {
							Map[left].ITType = ISOTILE_NONE;
							Map[left].Height += 4;
							Map[left].SubTile = 0;
							Set_Cell_Data_Region(left, WorkingRegionID);
						}

						if (My_In_Radar(right)) {
							Map[right].ITType = ISOTILE_NONE;
							Map[right].Height += 4;
							Map[right].SubTile = 0;
							Set_Cell_Data_Region(right, WorkingRegionID);
						}

						int seg = 0;
						int remaining = patch_w;
						while (seg < patch_w) {
							int column = seg + 2;
							if (remaining % 2) {
								Map.Set_Cursor_Pos(base + Cell(column, 1));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallNorth + 1];
								seg++;
								remaining--;
							} else {
								Map.Set_Cursor_Pos(base + Cell(column, 1));
								Map.PendingObject = IsometricTileTypes[IsometricTileTypeClass::WaterfallNorth + 2];
								seg += 2;
								remaining -= 2;
							}
							Map.Pick_Random_Tile_Variant(tile, ISOTILE_NONE + 1, height, WorkingRegionID, place_ok);
						}
						break;
					}

					default:
						break;
				}
			}
		}
	}

	int x_offsets[4] = { 0, 12, 0, -12 };
	int y_offsets[4] = { -12, 0, 12, 0 };

	if (success) {
		int index = direction / 2;
		head_x += (double)x_offsets[index];
		head_y += (double)y_offsets[index];
	}

	placed = success;
	return(success);
}


void MapGeneratorClass::Set_Cell_Data_Region(Cell const &cell, int region_id)
{
	MapRegionClass::CellData::Set_Region(cell, region_id);
}


int MapGeneratorClass::Get_Cell_Data_Region(Cell const &cell)
{
	return(MapRegionClass::CellData::Get_Region(cell));
}


void MapGeneratorClass::Set_Cell_Data_Spread(Cell const &cell, int patch_id)
{
	MapRegionClass::CellData::Set_Spread(cell, patch_id);
}


int MapGeneratorClass::Get_Cell_Data_Spread(Cell const &cell)
{
	return(MapRegionClass::CellData::Get_Spread(cell));
}


/// <summary>
/// Returns false if another region is in the way. The cells that were added until then stay in this
/// region.
/// </summary>
/// <param name="set_height">For the river below a waterfall. Sets the height of the new cells, and
/// also adds cells of the region above the waterfall.</param>
bool MapGeneratorClass::Grow_Region(int id, int rings, Rect rect, char set_height, char height)
{
	DynamicVectorClass<Cell> * cells = Build_Region_Border_Cell_List(id);

	DynamicVectorClass<Cell> * ncells;
	for (int i = 0; i < rings; i++) {
		ncells = new DynamicVectorClass<Cell>;
		ncells->Set_Growth_Step(3 * cells->Count());

		for (int j = 0; j < cells->Count(); j++) {
			for (int dir = 0; dir < FACING_COUNT; dir++) {
				Cell ncell = Adjacent_Cell((*cells)[j], (FacingType)dir);
				if (My_In_Radar(ncell) && rect.Is_Point_Within(Point2D(ncell.X, ncell.Y))) {
					MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(ncell);
					int rid = data.RegionID;
					bool reclaim = set_height && rid == id - 1;
					CellClass * cptr = &Map[ncell];
					if ((rid == 0 || reclaim) && (cptr->Is_Tile_Clear() || (reclaim && cptr->Is_Tile_With_Water()))) {
						ncells->Add(ncell);
						data.RegionID = id;
						if (set_height && cptr->Is_Tile_Clear()) {
							Map[ncell].Height = height;
						}
					} else if (rid != id) {
						delete cells;
						delete ncells;
						return(false);
					}
				}
			}
		}

		delete cells;
		cells = ncells;
	}

	delete cells;
	return(true);
}


/// <summary>
/// Moves the outer cells of a region to the region new_id and removes their tiles.
/// </summary>
bool MapGeneratorClass::Clear_Region_Border(int id, int rings, int new_id)
{
	int i;
	int j;

	DynamicVectorClass<Cell> * cells = Build_Region_Border_Cell_List(id);

	if (rings > 1) {
		Map.Reset_Iterator();
		CellClass *cptr = Map.Iterate();
		while (cptr != NULL) {
			MapRegionClass::Get_Cell_Data(cptr->Fetch_CellID()).SpreadID = 0;
			cptr = Map.Iterate();
		}
	}

	for (i = 0; i < rings; i++) {

		for (j = cells->Count() - 1; j >= 0; j--) {
			Cell c = (*cells)[j];
			MapRegionClass::CellData::Set_Region(c, new_id);
			CellClass *cptr = &Map[c];
			cptr->ITType = ISOTILE_CLEAR;
			cptr->SubTile = 0;
			cptr->Height = CellHeight;
		}

		if (i < rings - 1) {
			DynamicVectorClass<Cell> * ncells = new DynamicVectorClass<Cell>;
			ncells->Set_Growth_Step(cells->Count());

			for (j = cells->Count() - 1; j >= 0; j--) {
				Cell c = (*cells)[j];
				for (int dir = 0; dir < FACING_COUNT; dir++) {
					Cell ncell = Adjacent_Cell(c, (FacingType)dir);
					if (My_In_Radar(ncell)) {
						MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(ncell);
						if (data.RegionID == id && data.SpreadID != i + 1) {
							ncells->Add(ncell);
							data.SpreadID = i + 1;
						}
					}
				}
			}

			delete cells;
			cells = ncells;
		}
	}

	delete cells;

	if (rings > 1) {
		Map.Reset_Iterator();
		CellClass *cptr = Map.Iterate();
		while (cptr != NULL) {
			int grid_size = MapCellStride * MapCellStride;
			MapRegionClass::Get_Cell_Data(cptr->Fetch_CellID()).SpreadID = 0;
			cptr = Map.Iterate();
		}
	}

	return(true);
}


DynamicVectorClass<Cell> *MapGeneratorClass::Build_Region_Border_Cell_List(int id)
{
	DynamicVectorClass<Cell> *cells = new DynamicVectorClass<Cell>;
	cells->Set_Growth_Step(LocalWidth * LocalHeight);

	int grid_size = MapCellStride * MapCellStride;
	for (int i = 0; i < grid_size; i++) {
		Cell cell = RMGCellData[i].CellID;
		if (cell != Cell(0, 0) && MapRegionClass::CellData::Get_Region(cell) == id) {
			bool add = false;
			for (int facing = FACING_FIRST; facing < FACING_COUNT; facing++) {
				Cell ncell = Adjacent_Cell(cell, (FacingType)facing);
				if (My_In_Radar(ncell)) {
					if (MapRegionClass::CellData::Get_Region(ncell) != id) {
						add = true;
						break;
					}
				}
			}

			if (add) {
				cells->Add(cell);
			}
		}
	}

	return(cells);
}


/// <summary>
/// Adds land around the water to its region. Returns false if another region is in the way.
/// </summary>
/// <param name="claim_frontier">Add the cells that are still in the queue at the end, too.</param>
bool MapGeneratorClass::Grow_Water_Region(int region_id, float spread_scale, Rect const & bounds, Cell const & origin, bool claim_frontier)
{
	PriorityQueueClass<CellNode> queue(std::max(2 * LocalHeight * LocalWidth, 100));

	bool result_flag = true;

	// Start in the direction away from the waterfall.
	double angle = 0.0;
	if (bounds.X != 0) {
		angle = 0.0;
	} else if (bounds.Width != MAP_CELL_W) {
		angle = M_PI;
	}
	if (bounds.Y != 0) {
		angle = 3 * M_PI_2;
	} else if (bounds.Height != MAP_CELL_H) {
		angle = M_PI_2;
	}

	Clear_Cell_Data_Spreads();

	// Start with the border of the water.
	DynamicVectorClass<Cell> * seed_cells = Build_Region_Border_Cell_List(region_id);
	int seed_count = seed_cells->Count();

	int spread_count = 0;
	if (seed_count > 0) {
		do {
			Cell seed = (*seed_cells)[spread_count];
			if (seed.X >= bounds.X && seed.X < bounds.X + bounds.Width &&
				seed.Y >= bounds.Y && seed.Y < bounds.Y + bounds.Height) {

				CellNode newnode;
				newnode.Element = seed;
				newnode.Score = Get_Angle_Score(origin, seed, angle);
				queue.Insert(newnode);
			}
		} while (++spread_count < seed_count);
	}

	delete seed_cells;

	double scale = DetMath::log((double)seed_count);
	if (1.0 > scale) {
		scale = 1.0;
	}

	spread_count = (int)(1.0f / ((float)(1.0 / scale) * spread_scale) * 0.5f);
	spread_count += Pick_Random_UInt(0, spread_count / 2);

	std::optional<CellNode> node = queue.Extract_Min();

	int spread_step = 0;
	if (spread_count > 0) {
		while (true) {
			if (!result_flag || !node) {
				break;
			}

			MapRegionClass::CellData & ndata = MapRegionClass::Get_Cell_Data(node->Element);
			if (!ndata.RegionID) {
				if (Map[node->Element].Is_Tile_Clear()) {
					ndata.CanExpand = true;
					ndata.RegionID = region_id;
				}
			}

			for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = FacingType(dir + FACING_90)) {
				Cell newcell = Adjacent_Cell(node->Element, dir);
				if (My_In_Radar(newcell)) {
					int other_region;
					if (RMGCellData != NULL) {
						MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(newcell);
						if (!data.RegionID && data.SpreadID != region_id &&
							newcell.X >= bounds.X && newcell.X < bounds.X + bounds.Width &&
							newcell.Y >= bounds.Y && newcell.Y < bounds.Y + bounds.Height &&
							Map[newcell].Is_Tile_Clear()) {

							CellNode newnode;
							newnode.Element = newcell;
							newnode.Score = Get_Angle_Score(origin, newcell, angle);
							Set_Cell_Data_Spread(newcell, region_id);
							queue.Insert(newnode);
							continue;
						}
						other_region = MapRegionClass::Get_Cell_Data(newcell).RegionID;
						if (!other_region) {
							continue;
						}
					} else {
						other_region = -1;
					}

					if (other_region != region_id) {
						result_flag = false;
					}
				}
			}

			spread_step++;
			angle += Sample_Normal(0, M_PI_4);
			node = queue.Extract_Min();
			if (spread_step >= spread_count) {
				break;
			}
		}
	}

	if (claim_frontier) {
		std::optional<CellNode> remaining = queue.Extract_Min();
		while (remaining) {
			if (!result_flag) {
				break;
			}

			int other_region;
			if (RMGCellData != NULL) {
				MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(remaining->Element);
				other_region = data.RegionID;
				if (!other_region) {
					data.RegionID = region_id;
				} else if (other_region != region_id) {
					result_flag = false;
				}
			} else {
				if (-1 != region_id) {
					result_flag = false;
				}
			}

			remaining = queue.Extract_Min();
		}
	}


	return(result_flag);
}


double MapGeneratorClass::Get_Angle_Score(const Cell & cell1, const Cell & cell2, double ref_angle)
{
	static const double _random_weight = 2.0;
	static const double _angle_weight = 1.5;

	int dx = cell2.X - cell1.X;
	int dy = cell2.Y - cell1.Y;

	double angle = (dx != 0) ? DetMath::atan(-((double)dy / (double)dx)) : M_PI_2;
	if (dx < 0) {
		angle += M_PI;
	}

	double angle_diff = fabs(angle - ref_angle);
	while (angle_diff >= M_PI * 2) {
		angle_diff -= M_PI * 2;
	}
	if (angle_diff > M_PI) {
		angle_diff = M_PI * 2 - angle_diff;
	}

	return(RMG_RANDOM_DOUBLE2(_random_weight) + _angle_weight * angle_diff);
}


void MapGeneratorClass::Clear_Cell_Data_Spreads(void)
{
	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		Set_Cell_Data_Spread(cptr->Fetch_CellID(), 0);
		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Increase_Height_Except_ID(int cell_height, int id)
{
	Map.Reset_Iterator();
	CellClass *cptr = Map.Iterate();
	while (cptr != NULL) {
		int rid = Get_Cell_Data_Region(cptr->Fetch_CellID());
		if (rid != id) {
			cptr->Height += cell_height;
		}
		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Init_Regions(void)
{
	int i;

	MapRegionClass::Destroy_Cell_Regions();
	MapRegionClass::Create_Water_Regions();

	for (i = 0; i < MapRegionClass::MapRegions.Count(); i++) {
		MapRegionClass *ptr = MapRegionClass::MapRegions[i];
		if (ptr->ContainsWater) {
			ptr->Grow(4);
			ptr->Claim_Expandable_Cells();
		}
	}

	MapRegionClass::Create_Land_Regions(false);
}


bool MapGeneratorClass::Make_Regions(void)
{
	if (SeedData.Biome != BIOME_TUNDRA) {
		MapRegionClass::Make_Ice_Regions();
	}
	MapRegionClass::Make_Regions();
	return(Map.Build_All_Cliffs(0, -1));
}


bool MapGeneratorClass::Region_Cell_Count_At_Least(Rect const & rect, int region_id, int, int count)
{
	Cell cell(rect.X, rect.Y);
	int actual = 0;

	for (int y = 0; y < rect.Height; y++) {
		for (int x = 0; x < rect.Width; x++) {
			if (My_In_Radar(cell + Cell(x, y))) {
				if (MapRegionClass::CellData::Get_Region(cell + Cell(x, y)) == region_id) {
					actual++;
					if (actual >= count) {
						return(true);
					}
				}
			}
		}
	}

	return(false);
}


bool MapGeneratorClass::Expand_All_High_Ground(void)
{
	bool success = true;
	Map.Set_Cursor_Shape(NULL);
	Map.Reset_Iterator();
	CellClass *cptr = cptr = Map.Iterate();
	while (cptr != NULL) {
		if (!success) {
			break;
		}
		success = Map.Expand_High_Ground(cptr, -1);
		cptr = Map.Iterate();
	}
	return(success);
}


/// <summary>
/// Reserves the 400 closest cells for each start position. Returns false if one of them has less
/// room.
/// </summary>
bool MapGeneratorClass::Init_Start_Points(void)
{
	int player_index = 0;

	if (SeedData.NumPlayers > 0) {
		while (true) {
			Cell seed = Scen->Get_Waypoint_Cell((WAYPOINT)player_index);

			PriorityQueueClass<CellNode> queue(800);

			Clear_Cell_Data_Spreads();
			queue.Clear();

			int patch_id = player_index + 1;
			int spread_count = 0;
			CellNode seed_node;
			seed_node.Element = seed;
			seed_node.Score = 0.0f;
			MapRegionClass::Get_Cell_Data(seed).SpreadID = patch_id;
			queue.Insert(seed_node);

			std::optional<CellNode> node = queue.Extract_Min();
			if (!node) {
				break;
			}

			while (true) {
				if (spread_count >= 400) {
					break;
				}

				MapRegionClass::Get_Cell_Data(node->Element).Inviolate = true;

				for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
					Cell ncell = Adjacent_Cell(node->Element, dir);
					if (My_In_Radar(ncell) && MapRegionClass::Get_Cell_Data(ncell).SpreadID == 0) {
						if (Map[ncell].Is_Tile_Clear()) {
							CellNode newnode;
							newnode.Element = ncell;
							int dx = ncell.X - seed.X;
							int dy = ncell.Y - seed.Y;
							newnode.Score = std::sqrt((double)(dx * dx + dy * dy));
							MapRegionClass::Get_Cell_Data(ncell).SpreadID = patch_id;
							queue.Insert(newnode);
						}
					}
				}

				spread_count++;
				node = queue.Extract_Min();
				if (!node) {
					break;
				}
			}

			if (spread_count != 400) {
				break;
			}


			player_index = patch_id;
			if (patch_id >= SeedData.NumPlayers) {
				return(true);
			}
		}

		MapRegionClass::CellData::Clear_Inviolates();
		return(false);
	}
	return(true);
}


void MapGeneratorClass::Create_Tiberium(void)
{
	int tiberium_count = SeedData.NumPlayers * (30 * SeedData.Tiberium + 2500) / TiberiumLayoutCells->Count();
	int tib_index = 0;
	int layout_index = 0;

	if (TiberiumLayoutCells->Count() > 0) {
		do {
			// Place the Tiberium fields. use_blue_tiberium is true for green Tiberium, despite the
			// name.
			int amount = (int)((double)tiberium_count + Sample_Truncated_Normal(0.0, 50.0, -100.0, 100.0));
			bool use_blue_tiberium;
			bool use_tiberium_tree;
			if (SeedData.UseBlueTiberium) {
				use_blue_tiberium = Pick_Random_UInt(0, 100) < 70;
			} else {
				use_blue_tiberium = true;
			}
			if (use_blue_tiberium) {
				use_tiberium_tree = Pick_Random_UInt(0, 100) < 25;
			} else {
				use_tiberium_tree = false;
			}

			if (amount >= 0) {
				Create_Tiberium_Patch((*TiberiumLayoutCells)[layout_index], amount, layout_index + 1, use_blue_tiberium, use_tiberium_tree, 1);
			}
		} while (++layout_index < TiberiumLayoutCells->Count());
	}

	// Place a field near each start position. It is larger if the player is farther away from the
	// other fields.
	double *mean_distances = new double[SeedData.NumPlayers];
	double *mean_distances_start = mean_distances;
	int player_index = 0;
	if (SeedData.NumPlayers > 0) {
		double *dptr = mean_distances;
		do {
			double total_distance = 0.0;
			Cell waypoint = Scen->Get_Waypoint_Cell((WAYPOINT)player_index);
			if (TiberiumLayoutCells->Count() > 0) {
				int y = waypoint.Y;
				int x = waypoint.X;
				do {
					Cell c = (*TiberiumLayoutCells)[tib_index];
					total_distance += std::sqrt((double)((c.X - x) * (c.X - x) + (c.Y - y) * (c.Y - y)));
					tib_index++;
				} while (tib_index < TiberiumLayoutCells->Count());
				tib_index = 0;
			}
			player_index++;
			*dptr++ = total_distance / (double)TiberiumLayoutCells->Count();
		} while (player_index < SeedData.NumPlayers);
	}

	double min_mean_distance = 9999999.0;
	player_index = 0;
	while (player_index < SeedData.NumPlayers) {
		if (mean_distances[player_index] < min_mean_distance) {
			min_mean_distance = mean_distances[player_index];
		}
		player_index++;
	}

	bool use_blue_tiberium = false;
	if (!SeedData.UseBlueTiberium || Pick_Random_UInt(0, 100) < 75) {
		use_blue_tiberium = true;
	}

	static const double _distance_scale = 15.0;

	if (SeedData.NumPlayers > 0) {
		do {
			int d = (int)((*mean_distances - min_mean_distance) * _distance_scale) + 500;
			Create_Tiberium_Patch(Scen->Get_Waypoint_Cell((WAYPOINT)tib_index), d, tib_index + 1, use_blue_tiberium, use_blue_tiberium, 0);
			tib_index++;
			mean_distances++;
		} while (tib_index < SeedData.NumPlayers);
		mean_distances = mean_distances_start;
	}

	delete[] mean_distances;
}


/// <summary>
/// Creates a field near the cell, outside of the reserved area.
/// </summary>
/// <param name="count">The amount of Tiberium. A cell can have more than one.</param>
/// <param name="use_primary_tiberium">True for green, false for blue.</param>
void MapGeneratorClass::Create_Tiberium_Patch(Cell const &cell, int count, int patch_id, bool use_primary_tiberium, bool place_tree, bool spawn_wildlife)
{
	static char const *_tib_creature_names[] = {
		"JFISH",
		"VISC_SML",
		"VISC_LRG",
		"DOGGIE"
	};

	static char const *_tib_tree_names[] = {
		"TIBTRE01",
		"TIBTRE02",
		"TIBTRE03"
	};

	struct PoolSlot {
		int Index;
		float Score;

		bool operator<(PoolSlot const & other) const { return((double)Score < (double)other.Score); }
	};

	int placed_count = 0;
	std::vector<CellNode> nodes(10 * count);
	PriorityQueueClass<PoolSlot> queue(10 * count);

	bool queue_was_reset_for_spread = false;
	Cell spread_origin = cell;
	int restart_count = 0;
	Cell first_placed_cell = CELL_NONE;

	float tib_wildlife_factor = (float)SeedData.TiberiumWildlife * 0.01f;
	int wildlife_count = (int)((double)(unsigned int)(Pick_Random_UInt(0, 4) - 2) * tib_wildlife_factor);
	if (!Addon_Enabled(ADDON_FIRESTORM)) {
		wildlife_count = 0;
	}

	// A creature is created when placed_count reaches this.
	int wildlife_trigger = Pick_Random_UInt(0, count);
	HouseClass *neutral = House_From_HousesType(HouseTypeClass::From_Name("Neutral"));

	queue.Clear();
	int node_index = -1;
	int marker_index = 0;
	int visited = 1;

	while (placed_count < count) {
		if (restart_count >= 10) {
			break;
		}

		// Start again at the first cell. Cells that already have Tiberium get more.
		if (node_index < 0) {
			queue.Clear();

			Map.Reset_Iterator();
			CellClass *iter = Map.Iterate();
			while (iter != NULL) {
				Cell c = iter->CellID;
				Set_Cell_Data_Spread(c, 0);
				iter = Map.Iterate();
			}

			marker_index = 1;
			nodes[0].Element = cell;
			nodes[0].Score = 0;
			Set_Cell_Data_Spread(cell, patch_id);
			queue.Insert(PoolSlot{0, nodes[0].Score});

			std::optional<PoolSlot> taken = queue.Extract_Min();
			node_index = taken ? taken->Index : -1;
			queue_was_reset_for_spread = false;
			restart_count++;
			spread_origin = cell;
		}

		// Always read the cell from nodes[node_index]. The code below can overwrite it while the
		// neighbors are added, and every other order gives different fields for the same seed.
		CellClass *cellptr = &Map[nodes[node_index].Element];
		if (MapRegionClass::CellData::Is_Not_Inviolate(nodes[node_index].Element)) {
			// This is the first cell that isn't reserved, so the field starts here.
			if (!queue_was_reset_for_spread) {
				spread_origin = nodes[node_index].Element;
				queue.Clear();
				marker_index = 0;
				queue_was_reset_for_spread = true;
			}

			if (cellptr->Overlay == OVERLAY_NONE) {
				if (use_primary_tiberium) {
					cellptr->Overlay = OverlayType(Pick_Random_UInt(0, 11) + 102);	// OVERLAY_TIBERIUM01
				} else {
					cellptr->Overlay = OverlayType(Pick_Random_UInt(0, 11) + 127);	// OVERLAY_TIBERIUM2_01
				}
				placed_count++;
				visited++;
			} else {
				if (cellptr->OverlayData < OVERLAYDATA_TIBERIUM_MAX) {
					cellptr->OverlayData++;
					placed_count++;
					visited++;
				}
			}

			if (first_placed_cell == CELL_NONE) {
				first_placed_cell = nodes[node_index].Element;
			}

			// Create a creature.
			if (placed_count == wildlife_trigger && wildlife_count > 0 && spawn_wildlife) {
				int creature_index = Pick_Random_UInt(0, 3);
				FootClass *foot = NULL;
				if (creature_index < 3) {
					foot = new UnitClass(UnitTypes[UnitTypeClass::From_Name(_tib_creature_names[creature_index])], neutral);
				} else {
					foot = new InfantryClass(InfantryTypes[InfantryTypeClass::From_Name(_tib_creature_names[creature_index])], neutral);
				}

				if (foot != NULL) {
					if (!foot->Unlimbo(nodes[node_index].Element.As_Coord(), DIR_N)) {
						delete foot;
					}
				}

				wildlife_count--;
				if (visited < count) {
					wildlife_trigger = Pick_Random_UInt(visited, count);
				}
			}
		}

		CellNode *newnode = &nodes[marker_index];
		for (int dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
			Cell newcell = Adjacent_Cell(nodes[node_index].Element, (FacingType)dir);
			if (Map.In_Local_Radar(newcell, true)) {
				CellClass *newcellptr = &Map[newcell];
				if (newcellptr->Is_Tile_Clear()) {
					if ((newcellptr->Overlay == OVERLAY_NONE && Get_Cell_Data_Spread(newcell) != patch_id)
							|| (newcellptr->OverlayData < OVERLAYDATA_TIBERIUM_MAX && newcellptr->Tiberium_Type_Here() != TIBERIUM_NONE)) {
						newnode->Element = newcell;
						newnode->Score = Get_Tiberium_Score(spread_origin, newcell);
						Set_Cell_Data_Spread(newcell, patch_id);
						marker_index++;
						queue.Insert(PoolSlot{(int)(newnode - nodes.data()), newnode->Score});
						newnode++;
					}
				}
			}
		}

		std::optional<PoolSlot> taken = queue.Extract_Min();
		node_index = taken ? taken->Index : -1;
	}

	if (place_tree) {
		if (first_placed_cell != CELL_NONE) {
			Map[first_placed_cell].Overlay = OVERLAY_NONE;
			new TerrainClass(TerrainTypes[TerrainTypeClass::From_Name(_tib_tree_names[Pick_Random_UInt(0, 2)])], first_placed_cell);
		}
	}

}


double MapGeneratorClass::Get_Tiberium_Score(const Cell & cell1, const Cell & cell2) const
{
	static const double _random_range = 5.0;

	int x = cell1.X - cell2.X;
	int y = cell1.Y - cell2.Y;
	double dist = std::sqrt(x * x + y * y);
	return(RMG_RANDOM_DOUBLE(_random_range) + dist);
}


void MapGeneratorClass::Seed_Hill_Heights(void)
{
	static const double scale = 0.005;

	int i;
	int grid_size = MapCellStride * MapCellStride;
	double height_step = SeedData.Hills * 0.001 + 0.1;
	double min_volatility = SeedData.Hills * 0.0025;
	double max_volatility = SeedData.Hills * 0.005;

	if (min_volatility >= scale) {
		// Calculate the height from the neighbors to the west and north, with a random change.
		for (i = 0; i < grid_size; i++) {
			MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(i);
			Cell cell = data.CellID;
			if (cell != Cell(0, 0)) {
				data.HillVolatility = 0;
				double up_height = 0.0;
				double height_trend = 0.0;

				if (My_In_Radar(cell - Cell(1, 1))) {
					up_height = MapRegionClass::Get_Cell_Data(cell - Cell(1, 1)).HillHeight;
				}

				Cell newcell = cell - Cell(1, 0);
				if (My_In_Radar(newcell)) {
					MapRegionClass::CellData & data2 = MapRegionClass::Get_Cell_Data(newcell);
					data.HillHeight += data2.HillHeight;
					data.HillVolatility = data2.HillVolatility;
					height_trend += data2.HillHeight - up_height;
				} else {
					data.HillHeight = data.HillHeight;
					data.HillVolatility = min_volatility;
				}

				newcell = cell - Cell(0, 1);
				if (My_In_Radar(newcell)) {
					MapRegionClass::CellData & data2 = MapRegionClass::Get_Cell_Data(newcell);
					data.HillHeight += data2.HillHeight;
					data.HillVolatility += data2.HillVolatility;
					height_trend += data2.HillHeight - up_height;
				} else {
					data.HillHeight = data.HillHeight;
					data.HillVolatility += min_volatility;
				}

				data.HillHeight *= 0.5;
				data.HillVolatility *= 0.5;
				if (height_trend > 0.0) {
					height_trend = height_step;
				} else if (height_trend < 0.0) {
					height_trend = -height_step;
				}
				const double mean = 0.0;
				data.HillVolatility += Sample_Truncated_Normal(mean, scale, -data.HillVolatility, max_volatility - data.HillVolatility);

				if (!data.Inviolate) {
					double min_height = -2.0 - data.HillHeight;
					double max_height = 2.0 - data.HillHeight;
					double trend;
					if (height_trend < min_height) {
						trend = min_height;
					} else if (height_trend > max_height) {
						trend = max_height;
					} else {
						trend = height_trend;
					}
					data.HillHeight += Sample_Truncated_Normal(trend, data.HillVolatility, min_height, max_height);
				}
			}
		}

		// Round to full levels.
		for (i = 0; i < grid_size; i++) {
			MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(i);
			if (data.HillHeight < 0) {
				data.HillHeight = (int)(data.HillHeight - 0.5);
			}
			if (data.HillHeight > 0) {
				data.HillHeight = (int)(data.HillHeight + 0.5);
			}
		}
	}
}


// Keeps the ground next to shores and cliffs flat.
void MapGeneratorClass::Seed_Hill_Anchors(void)
{
	Map.Reset_Iterator();

	CellClass * cptr = Map.Iterate();
	while (cptr != NULL) {
		if (cptr->Is_Tile_Shore()) {
			for (int dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
				Cell cell = Adjacent_Cell(cptr->Fetch_CellID(), (FacingType)dir);
				if (My_In_Radar(cell) && Map[cell].Is_Tile_Clear()) {
					MapRegionClass::Get_Cell_Data(cell).HillHeight = 0.5;
					MapRegionClass::Get_Cell_Data(cell).Inviolate = true;
					break;
				}
			}
		} else if (cptr->Is_Tile_Cliff()) {
			for (int dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
				Cell cell = Adjacent_Cell(cptr->Fetch_CellID(), (FacingType)dir);
				if (My_In_Radar(cell) && Map[cell].Is_Tile_Clear()) {
					MapRegionClass::Get_Cell_Data(cell).Inviolate = true;
					break;
				}
			}
		}
		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Generate_Hills(void)
{
	Seed_Hill_Anchors();
	Seed_Hill_Heights();

	Init_Deform_Grid_RMG();

	int grid_size = MapCellStride * MapCellStride;
	for (int i = 0; i < grid_size; i++) {
		MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(i);
		if (data.CellID != Cell(0, 0)) {
			CellClass * cellptr = &Map[data.CellID];
			int change = cellptr->Height + data.HillHeight - Get_Deformed_Cell_Height(cellptr);
			int steps = abs(change);
			int direction = change < 0 ? -1 : 1;
			while (steps > 0) {
				Deform_Cell_RMG(data.CellID, direction, 0, Get_Deformable_Cell_Corners(cellptr, direction));
				steps--;
			}
		}
	}

	Commit_Deform_Grid_RMG();

	Map.Reset_Iterator();
	CellClass * cptr = Map.Iterate();

	Cell offsets[] = { Cell(0, 0), Cell(1, 0), Cell(1, 1), Cell(0, 1)};
	RampType ramps[] = { RAMP_MID_SE, RAMP_MID_SW, RAMP_MID_NW, RAMP_MID_NE };

	// Remove hills and pits that have only one raised or lowered point.
	while (cptr != NULL) {
		int height_step = 0;
		bool raise = true;
		if (cptr->Ramp == RAMP_CORNER_NW) {
			for (int i = 0; i < ARRAY_SIZE(offsets); i++) {
				if (Map[cptr->Fetch_CellID() + offsets[i]].Ramp != RAMP_CORNER_NW + i) {
					raise = false;
				}
			}
		} else if (cptr->Ramp == RAMP_MID_SE) {
			height_step += 1;
			for (int i = 0; i < ARRAY_SIZE(offsets); i++) {
				if (Map[cptr->Fetch_CellID() + offsets[i]].Ramp != ramps[i]) {
					raise = false;
				}
			}
		} else {
			raise = false;
		}

		if (raise) {
			for (int i = 0; i < ARRAY_SIZE(offsets); i++) {
				CellClass * cellptr = &Map[cptr->Fetch_CellID() + offsets[i]];
				cellptr->ITType = ISOTILE_NONE;
				cellptr->SubTile = 0;
				cellptr->Ramp = RAMP_NONE;
				cellptr->Height += height_step;
			}
		}

		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Seed_Vegetation(void)
{
	Map.Reset_Iterator();
	CellClass * cptr = Map.Iterate();

	int index = SeedData.Biome - 2;
	double density = SeedData.Vegetation * 0.01;

	// Rough, green, sand, forest.
	double chances[3][4] = {
		{0.005,   0.02,  0.0,  0.003},	// Temperate
		{0.01,    0.0,   0.03, 0.001},	// Desert
		{0.005,   0.02,  0.0,  0.003}	// Mutated
	};

	while (cptr != NULL) {
		MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(cptr->Fetch_CellID());
		if (cptr->Is_Tile_Shore()) {
			for (int x = cptr->Fetch_CellID().X - 2; x < cptr->Fetch_CellID().X + 3; x++) {
				for (int y = cptr->Fetch_CellID().Y - 2; y < cptr->Fetch_CellID().Y + 3; y++) {
					if (My_In_Radar(Cell(x, y))) {
						data.RoughTileChance = chances[index][0];
						data.GreenTileChance = density * chances[index][1] * 10.0;
						data.SandTileChance = 0;
						data.ForestChance = density * chances[index][3] * 10.0;
					}
				}
			}
		} else if (data.RoughTileChance == 0.0) {
			data.RoughTileChance = chances[index][0];
			data.GreenTileChance = density * chances[index][1];
			data.SandTileChance = chances[index][2];
			data.ForestChance = density * chances[index][3];
		}
		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Seed_Arctic_Vegetation(void)
{
	int index = SeedData.Biome;

	// Rough, forest, rocks. The chance for rocks is stored in SandTileChance.
	double chances[2][3] = {
		{0.005,   0.0005, 0.002},	// Tundra
		{0.005,   0.0015, 0.001}	// Taiga
	};

	Map.Reset_Iterator();
	CellClass * cptr = Map.Iterate();

	double density = SeedData.Vegetation * 0.01;
	while (cptr != NULL) {
		MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(cptr->Fetch_CellID());
		data.RoughTileChance = chances[index][0];
		data.ForestChance = density * chances[index][1];
		data.SandTileChance = chances[index][2];
		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Generate_Vegetation(void)
{
	CellClass * cptr;

	// Place the mold and the crystals.
	if (SeedData.Biome == BIOME_MUTATED) {
		int map_size = ((SeedData.Width + 1) * (SeedData.Height + 1));

		int mold_count = Pick_Random_UInt(3, (map_size / 4) + 4);
		while (mold_count > 0) {
			Generate_Mold();
			mold_count--;
		}

		DynamicVectorClass<Cell> crystal_cliffs;
		Map.Reset_Iterator();
		cptr = Map.Iterate();
		while (cptr != NULL) {
			// Only these cliffs have a version with crystals.
			if (cptr->Is_Tile_Cliff() && cptr->SubTile == 0) {
				int cliff = cptr->ITType - IsometricTileTypeClass::CliffSet;
				if ((cliff >= 4 && cliff <= 6 || cliff >= 14 && cliff <= 16)) {
					crystal_cliffs.Add(cptr->CellID);
				}
			}
			cptr = Map.Iterate();
		}

		int crystal_count = Pick_Random_UInt(6, (SeedData.Width + 1) * (SeedData.Height + 1) + 8);
		while (crystal_count > 0) {
			if (Pick_Random_UInt(0, 1) == 0 && crystal_cliffs.Count() > 0) {
				int cell_index = Pick_Random_UInt(0, crystal_cliffs.Count() - 1);
				Generate_Crystals(crystal_cliffs[cell_index]);
				crystal_cliffs.Delete_Index(cell_index);
			} else {
				Generate_Crystals(MapRegionClass::Pick_Random_Clear_Map_Cell());
			}
			crystal_count--;
		}
	}

	// Place rough ground tiles.
	if (SeedData.Biome == BIOME_MUTATED || SeedData.Biome == BIOME_DESERT) {
		int rough_count = Pick_Random_UInt(5, 30);
		int placed = 0;
		for (int tries = 0; tries < rough_count * 20 && placed < rough_count; tries++) {
			IsometricTileType rough_tile = IsometricTileType(IsometricTileTypeClass::RoughGround + Pick_Random_UInt(0, 9));
			Cell c = MapRegionClass::Pick_Random_Map_Cell();
			if (Can_Place_Tile(rough_tile, c, false, false)) {
				Place_Tile(rough_tile, c);
				placed++;
			}
		}
	}

	Clear_Cell_Data_Spreads();

	Map.Reset_Iterator();
	cptr = Map.Iterate();

	int mean_index = SeedData.Biome - 2;
	// Average number of cells in a patch: green, rough, sand.
	int means[3][3] = {
		{30, 20, 20},	// Temperate
		{20, 20, 40},	// Desert
		{30, 20, 20}	// Mutated
	};

	while (cptr != NULL) {
		MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(cptr->Fetch_CellID());
		if (cptr->Is_Tile_Clear() && cptr->Ramp == RAMP_NONE && cptr->Overlay == OVERLAY_NONE && cptr->Cell_Occupier() == NULL && !data.Inviolate) {
			Cell cell = cptr->Fetch_CellID();
			int origin_id = cell.X + cell.Y * MAP_CELL_W;
			if (Random_Fraction() < data.GreenTileChance) {
				Place_Tile_Patch(cptr, IsometricTileTypeClass::GreenTile, Sample_Truncated_Normal(means[mean_index][0], 20, 4, 80), origin_id, false);
			} else {
				if (Random_Fraction() < data.RoughTileChance) {
					Place_Tile_Patch(cptr, IsometricTileTypeClass::RoughTile, Sample_Truncated_Normal(means[mean_index][1], 20, 4, 80), origin_id, false);
				} else {
					if (Random_Fraction() < data.SandTileChance) {
						Place_Tile_Patch(cptr, IsometricTileTypeClass::SandTile, Sample_Truncated_Normal(means[mean_index][2], 20, 4, 80), origin_id, false);
					} else {
						if (Random_Fraction() < data.ForestChance) {
							Place_Forest(cptr, Sample_Truncated_Normal(25, 10, 10, 35), Sample_Truncated_Normal(0.2, 0.1, 0.05, 0.4));
						}
					}
				}
			}
		}
		cptr = Map.Iterate();
	}

	Map.Reset_Iterator();
	cptr = Map.Iterate();
	while (cptr != NULL) {
		cptr->Fixup_LAT();
		cptr = Map.Iterate();
	}

	// Place rocks.
	int overlay_count = Pick_Random_UInt(0, Map_Cell_Count() / 100);
	if (SeedData.Biome == BIOME_TEMPERATE) {
		overlay_count /= 2;
	}

	int placed = 0;
	for (int tries = 0; tries < overlay_count * 5 && placed < overlay_count; tries++) {
		CellClass * cellptr = &Map[MapRegionClass::Pick_Random_Map_Cell()];
		if (cellptr->Overlay == OVERLAY_NONE) {
			if (cellptr->Is_Tile_Clear_To_Sand_LAT()) {
				cellptr->Overlay = OverlayType(Pick_Random_UInt(0, 4) + OVERLAY_SAND_ROCK_01);
			} else {
				if (cellptr->Is_Tile_Clear() || cellptr->Is_Tile_Clear_To_Green_LAT()) {
					cellptr->Overlay = OverlayType(Pick_Random_UInt(0, 4) + OVERLAY_CLEAR_ROCK_01);
				}
			}
			cellptr->OverlayData = 0;
			cellptr->Recalc_Attributes();
			placed++;
		}
	}
}


void MapGeneratorClass::Generate_Arctic_Vegetation(void)
{
	CellClass * cptr;

	int rough_count = Pick_Random_UInt(5, 30);
	int placed = 0;
	for (int tries = 0; tries < rough_count * 20 && placed < rough_count; tries++) {
		IsometricTileType rough_tile = IsometricTileType(IsometricTileTypeClass::RoughGround + Pick_Random_UInt(0, 9));
		Cell c = MapRegionClass::Pick_Random_Map_Cell();
		if (Can_Place_Tile(rough_tile, c, false, false)) {
			Place_Tile(rough_tile, c);
			placed++;
		}
	}

	Clear_Cell_Data_Spreads();

	Map.Reset_Iterator();
	cptr = Map.Iterate();

	int mean_index = SeedData.Biome;
	int means[3] = {
		20,	// Tundra
		20,	// Taiga
		0,	// Temperate
	};

	while (cptr != NULL) {
		MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(cptr->Fetch_CellID());
		if (cptr->Is_Tile_Clear() && cptr->Ramp == RAMP_NONE && !data.Inviolate) {
			Cell cell = cptr->CellID;
			int origin_id = cell.X + cell.Y * MAP_CELL_W;
			if (Random_Fraction() < data.RoughTileChance) {
				Place_Tile_Patch(cptr, IsometricTileTypeClass::RoughTile, Sample_Truncated_Normal(means[mean_index], 15, 4, 60), origin_id, false);
			}
			if (Random_Fraction() < data.ForestChance && !data.Forested && !data.Inviolate) {
				Place_Forest(cptr, Sample_Truncated_Normal(30, 10, 10, 45), Sample_Truncated_Normal(0.2, 0.1, 0.05, 0.4));
			}
			if (Random_Fraction() < data.SandTileChance) {
				Place_Tile_Patch(cptr, IsometricTileTypeClass::Rocks, Sample_Truncated_Normal(means[mean_index], 11, 3, 30), origin_id, false);
			}
		}
		cptr = Map.Iterate();
	}

	Map.Reset_Iterator();
	cptr = Map.Iterate();
	while (cptr != NULL) {
		cptr->Fixup_LAT();
		cptr = Map.Iterate();
	}
}


// density is the chance for a tree in each cell, from 0 to 1.
void MapGeneratorClass::Place_Forest(CellClass const * cellptr, int count, double density)
{
	PriorityQueueClass<CellNode> queue(10 * count);
	int i = 0;
	queue.Clear();

	Cell cell = cellptr->Fetch_CellID();
	CellNode seed_node;
	seed_node.Element = cell;
	seed_node.Score = 0;

	MapRegionClass::Get_Cell_Data(cellptr->Fetch_CellID()).Forested = true;

	queue.Insert(seed_node);

	std::optional<CellNode> node = queue.Extract_Min();

	int min_tree = 1;
	int max_tree = 25;
	if (SeedData.Biome != BIOME_DESERT && SeedData.Biome != BIOME_MUTATED) {
		if (SeedData.Biome == BIOME_TEMPERATE) {
			max_tree = 20;
		}
	} else {
		min_tree = 21;
	}

	while (i < count && node) {
		CellClass * cptr = &Map[node->Element];
		if (cptr->Is_Tile_Clear() && cptr->Cell_Occupier() == NULL && cptr->Overlay == OVERLAY_NONE && cptr->Land_Type() != LAND_ROCK) {
			if (Random_Fraction() < density) {
				char tree_name[20];
				int tree_index = Pick_Random_UInt(min_tree, max_tree);
				sprintf(tree_name, "TREE%d%d", tree_index / 10, tree_index % 10);
				new TerrainClass(TerrainTypes[TerrainTypeClass::From_Name(tree_name)], cptr->Fetch_CellID());
			}
		}

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
			Cell newcell = Adjacent_Cell(node->Element, dir);
			if (My_In_Radar(newcell)) {
				MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(newcell);
				if (!data.Forested && !data.Inviolate) {
					CellNode newnode;
					newnode.Element = newcell;
					newnode.Score = Get_Forest_Score(cellptr->Fetch_CellID(), newcell);
					data.Forested = true;
					queue.Insert(newnode);
				}
			}
		}

		i++;
		node = queue.Extract_Min();
	}

}


double MapGeneratorClass::Get_Forest_Score(const Cell & cell1, const Cell & cell2) const
{
	static const double _random_range = 5.0;

	int x = cell1.X - cell2.X;
	int y = cell1.Y - cell2.Y;
	double dist = std::sqrt(x * x + y * y);
	return(RMG_RANDOM_DOUBLE(_random_range) + dist);
}


/// <summary>
/// Call Clear_Cell_Data_Spreads before the first patch.
/// </summary>
/// <param name="origin_id">A different number for each patch.</param>
void MapGeneratorClass::Place_Tile_Patch(CellClass * cellptr, IsometricTileType ittype, int count, int origin_id, bool on_pavement)
{
	PriorityQueueClass<CellNode> queue(10 * count);
	int i = 0;
	queue.Clear();

	Cell cell = cellptr->Fetch_CellID();
	CellNode seed_node;
	seed_node.Element = cell;
	seed_node.Score = 0;

	MapRegionClass::Get_Cell_Data(cellptr->Fetch_CellID()).SpreadID = origin_id;

	queue.Insert(seed_node);

	std::optional<CellNode> node = queue.Extract_Min();
	while (i < count && node) {
		CellClass * cptr = &Map[node->Element];
		cptr->ITType = ittype;

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
			Cell newcell = Adjacent_Cell(node->Element, dir);
			if (My_In_Radar(newcell)) {
				CellClass * newcellptr = &Map[newcell];
				if (newcellptr->Is_Tile_Clear() || on_pavement && (newcellptr->Is_Tile_Pavement() || newcellptr->Is_Tile_Misc_Pavement())) {
					if (MapRegionClass::Get_Cell_Data(newcell).SpreadID != origin_id && newcellptr->Ramp == RAMP_NONE && newcellptr->Overlay == OVERLAY_NONE && newcellptr->Cell_Occupier() == NULL) {
						CellNode newnode;
						newnode.Element = newcell;
						newnode.Score = Get_Tile_Patch_Score(cellptr->Fetch_CellID(), newcell);
						MapRegionClass::Get_Cell_Data(newcell).SpreadID = origin_id;
						queue.Insert(newnode);
					}
				}
			}
		}

		i++;
		node = queue.Extract_Min();
	}

}


double MapGeneratorClass::Get_Tile_Patch_Score(const Cell & cell1, const Cell & cell2) const
{
	static const double _random_range = 5.0;

	int x = cell1.X - cell2.X;
	int y = cell1.Y - cell2.Y;
	double dist = std::sqrt(x * x + y * y);
	return(RMG_RANDOM_DOUBLE(_random_range) + dist);
}


void MapGeneratorClass::Generate_Mold(void)
{
	Cell mold_origin = CELL_NONE;
	int tries = 0;

	DebugString("Generating mold\n");

	while (mold_origin == CELL_NONE) {
		Cell c = MapRegionClass::Pick_Random_Clear_Map_Cell();
		if (Is_Cell_Area_Clear(Rect(c.X - 1, c.Y - 1, 3, 3), true)) {
			mold_origin = c;
		}
		if (++tries >= 200) {
			break;
		}
	}

	if (mold_origin == CELL_NONE) {
		return;
	}

	// Add the mold cells.
	DynamicVectorClass<Cell> cells;
	cells.Set_Growth_Step(500);

	int spread_count = Pick_Random_UInt(30, 150);
	int heap_size = std::max(100, 6 * spread_count);

	PriorityQueueClass<CellNode> queue(heap_size);
	queue.Clear();

	int marker_index = 1;
	CellNode seed_node;
	seed_node.Element = mold_origin;
	seed_node.Score = 0;
	queue.Insert(seed_node);

	std::optional<CellNode> node = queue.Extract_Min();
	int spread_step = 0;
	while (spread_step < spread_count && node) {
		CellClass * cptr = &Map[node->Element];
		cptr->ITType = IsometricTileTypeClass::BlueMoldTile;
		cptr->SubTile = 0;
		cells.Add(cptr->CellID);

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = FacingType(dir + FACING_90)) {
			Cell newcell = Adjacent_Cell(node->Element, dir);
			if (My_In_Radar(newcell)) {
				MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(newcell);

				bool can_spread = true;
				for (FacingType dir2 = FACING_FIRST; dir2 < FACING_COUNT; dir2 = FacingType(dir2 + FACING_90)) {
					Cell adj = Adjacent_Cell(newcell, dir2);
					CellClass * adjptr = &Map[adj];
					if (!adjptr->Is_Tile_Clear() && adjptr->ITType != IsometricTileTypeClass::BlueMoldTile) {
						can_spread = false;
						break;
					}
				}

				if (can_spread && !data.Inviolate && marker_index < heap_size) {
					CellNode newnode;
					newnode.Element = newcell;
					newnode.Score = Get_Spread_Score(mold_origin, newcell, spread_step);
					data.SpreadID = WorkingRegionID;
					marker_index++;
					queue.Insert(newnode);
				}
			}
		}

		spread_step++;
		node = queue.Extract_Min();
	}

	int i;
	for (i = 0; i < cells.Count(); i++) {
		Map[cells[i]].Fixup_LAT();
	}

	int foliage_count = Pick_Random_UInt(0, 4);
	for (i = 0; i < foliage_count; i++) {
		Cell c = CELL_NONE;
		int local_tries = 0;
		while (c == CELL_NONE) {
			c = cells[Pick_Random_UInt(0, cells.Count() - 1)];
			if (Map[c].ITType != IsometricTileTypeClass::BlueMoldTile) {
				c = CELL_NONE;
			}
			if (++local_tries >= 200) {
				break;
			}
		}

		if (c == CELL_NONE) {
			break;
		}

		if (Map[c].Cell_Terrain(false) == NULL && Map[c].Overlay == OVERLAY_NONE) {
			if (Random_Fraction() < 0.75) {
				char terrain_name[8];
				int terrain_index = Pick_Random_UInt(1, 5);
				sprintf(terrain_name, "FONA0%d", terrain_index);
				new TerrainClass(TerrainTypes[TerrainTypeClass::From_Name(terrain_name)], c);
			} else {
				Map[c].Overlay = OVERLAY_LARGE_TIBERIUM01;
				Map[c].OverlayData = 0;
			}
		}
	}

	DebugString("Mold heap size: %d -- Marker Index: %d\n", heap_size, marker_index);

}


// The cell must be clear, or the first cell of a cliff that has a version with crystals.
void MapGeneratorClass::Generate_Crystals(const Cell & cell)
{
	bool on_cliff = false;

	Cell cliff_seed = CELL_NONE;
	Cell crystal_origin;

	DebugString("Generating crystal\n");

	// Replace the cliff, and start on the side where there is room.
	if (!Map[cell].Is_Tile_Clear()) {
		on_cliff = true;

		int cliff = Map[cell].ITType - IsometricTileTypeClass::CliffSet;
		if (cliff >= 4 && cliff <= 6) {
			if (Is_Cell_Area_Clear(Rect(cell.X, cell.Y - 1, 2, 1), false) && Pick_Random_UInt(0, 1) == 0) {
				Place_Tile((IsometricTileType)(IsometricTileTypeClass::CrystalCliff), cell, -1, Map[Cell(cell.X, cell.Y + 1)].Height + 4);
				crystal_origin = Cell(cell.X, cell.Y - 1);
				cliff_seed = Cell(cell.X + 1, cell.Y - 1);
			} else {
				if (!Is_Cell_Area_Clear(Rect(cell.X, cell.Y + 2, 2, 1), false)) {
					return;
				}
				Place_Tile((IsometricTileType)(IsometricTileTypeClass::CrystalCliff + 1), cell, -1, Map[Cell(cell.X, cell.Y + 1)].Height + 4);
				crystal_origin = Cell(cell.X, cell.Y + 2);
				cliff_seed = Cell(cell.X + 1, cell.Y + 2);
			}
		} else if (cliff >= 14 && cliff <= 16) {
			if (Is_Cell_Area_Clear(Rect(cell.X - 1, cell.Y, 1, 2), false) && Pick_Random_UInt(0, 1) == 0) {
				Place_Tile((IsometricTileType)(IsometricTileTypeClass::CrystalCliff + 4), cell, -1, Map[Cell(cell.X + 1, cell.Y)].Height + 4);
				crystal_origin = Cell(cell.X - 1, cell.Y);
				cliff_seed = Cell(cell.X - 1, cell.Y + 1);
			} else {
				if (!Is_Cell_Area_Clear(Rect(cell.X + 2, cell.Y, 1, 2), false)) {
					return;
				}
				Place_Tile((IsometricTileType)(IsometricTileTypeClass::CrystalCliff + 5), cell, -1, Map[Cell(cell.X + 1, cell.Y)].Height + 4);
				crystal_origin = Cell(cell.X + 2, cell.Y);
				cliff_seed = Cell(cell.X + 2, cell.Y + 1);
			}
		} else {
			return;
		}
	} else {
		crystal_origin = cell;
	}

	if (crystal_origin == CELL_NONE) {
		return;
	}

	// Add the crystal cells.
	DynamicVectorClass<Cell> cells;
	cells.Set_Growth_Step(500);
	int spread_count = Pick_Random_UInt(30, 150);
	int heap_size = 6 * spread_count;
	if (heap_size < 100) {
		heap_size = 100;
	}

	PriorityQueueClass<CellNode> queue(heap_size);
	queue.Clear();

	int marker_index = 0;
	if (on_cliff) {
		CellNode seed_node;
		seed_node.Element = cliff_seed;
		seed_node.Score = 0;
		marker_index = 1;
		queue.Insert(seed_node);
	}

	CellNode seed;
	seed.Element = crystal_origin;
	seed.Score = 0;
	marker_index++;
	queue.Insert(seed);

	std::optional<CellNode> node = queue.Extract_Min();
	int spread_step = 0;
	while (spread_step < spread_count) {
		if (!node) {
			break;
		}
		CellClass *cptr = &Map[node->Element];
		cptr->ITType = IsometricTileTypeClass::CrystalTile;
		cptr->SubTile = 0;
		cells.Add(cptr->CellID);

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir = FacingType(dir + FACING_90)) {
			Cell newcell = Adjacent_Cell(node->Element, dir);
			if (My_In_Radar(newcell)) {
				MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(newcell);
				if (Map[newcell].Is_Tile_Clear() && Map[newcell].Overlay == OVERLAY_NONE && marker_index < heap_size) {
					CellNode newnode;
					newnode.Element = newcell;
					newnode.Score = Get_Spread_Score(crystal_origin, newcell, spread_step);
					data.SpreadID = WorkingRegionID;
					marker_index++;
					queue.Insert(newnode);
				}
			}
		}

		spread_step++;
		node = queue.Extract_Min();
	}

	int i;
	for (i = 0; i < cells.Count(); i++) {
		Map[cells[i]].Fixup_LAT();
	}

	int foliage_count = Pick_Random_UInt(0, 5);
	for (i = 0; i < foliage_count; i++) {
		Cell c = CELL_NONE;
		int local_tries = 0;
		while (c == CELL_NONE) {
			c = cells[Pick_Random_UInt(0, cells.Count() - 1)];
			if (Map[c].ITType != IsometricTileTypeClass::CrystalTile || MapRegionClass::Get_Cell_Data(c).Inviolate) {
				c = CELL_NONE;
			}
			if (++local_tries >= 200) {
				break;
			}
		}

		if (c == CELL_NONE) {
			break;
		}

		if (Map[c].Cell_Terrain(false) == NULL) {
			char terrain_name[8];
			int terrain_index = Pick_Random_UInt(6, 15);
			sprintf(terrain_name, "FONA%d%d", terrain_index / 10, terrain_index % 10);
			new TerrainClass(TerrainTypes[TerrainTypeClass::From_Name(terrain_name)], c);
		}
	}

	DebugString("Mold heap size: %d -- Marker Index: %d\n", heap_size, marker_index);

}

// Chances that a civilian building or unit starts damaged.
double ConditionRedChances[BIOME_COUNT] = {0.5, 0.2, 0.2, 0.6, 0.8};
double ConditionYellowChances[BIOME_COUNT] = {0.5, 0.3, 0.2, 0.5, 0.95};


void MapGeneratorClass::Generate_Urban_Areas(void)
{
	int count = (SeedData.Cities + 0.32) * 3;
	int tries = 0;
	int placed = 0;

	Init_Dirt_Roads();

	while (true) {
		if (placed >= count) {
			break;
		}
		Cell cell(0, 0);
		int tries_here = 0;
		while (true) {
			cell = MapRegionClass::Pick_Random_Clear_Map_Cell();
			if (++tries_here >= 20) break;
			if (MapRegionClass::CellData::Is_Not_Inviolate(cell) || Is_Area_Cliff_Free(cell)) {
				break;
			}
		}

		if (Random_Fraction() < (1.0 - SeedData.Cities)) {
			if (Generate_Rural_Roads(cell)) {
				Generate_Rural_Buildings(cell);
				Generate_Rural_Units(cell);
				placed++;
			}
		} else {
			if (tries_here != 20) {
				int size = Sample_Truncated_Normal(2 * Map.PlayRect.Width * Map.PlayRect.Height / 30, 300, 100, 2000);
				DynamicVectorClass<Cell> * cells = Create_Urban_Area(cell, size);
				if (cells != NULL) {
					Generate_Urban_Roads(*cells);
					Generate_Urban_Buildings(*cells);
					Generate_Urban_Units(*cells);
					Generate_Urban_Pavement(*cells);
					placed++;
					delete cells;
				}
			}
			tries++;
		}

		if (tries >= 10) {
			break;
		}
	}
}


/// <summary>
/// Paves an area for a city. Returns NULL if there wasn't enough room. Delete the result.
/// </summary>
DynamicVectorClass<Cell> * MapGeneratorClass::Create_Urban_Area(Cell const & cell, int size)
{
	PriorityQueueClass<CellNode> queue(10 * size);
	queue.Clear();

	int processed = 0;

	Map.Reset_Iterator();
	CellClass * cptr = Map.Iterate();
	while (cptr != NULL) {
		Cell c = cptr->CellID;
		Set_Cell_Data_Spread(c, 0);
		cptr = Map.Iterate();
	}

	CellNode seed_node;
	seed_node.Element = (Cell &)cell;
	seed_node.Score = 0;
	Set_Cell_Data_Spread(cell, 1);
	queue.Insert(seed_node);

	std::optional<CellNode> node = queue.Extract_Min();

	DynamicVectorClass<Cell> * cells = new DynamicVectorClass<Cell>;
	cells->Set_Growth_Step(size + 2);

	while (size > processed && node) {
		Map[node->Element].ITType = IsometricTileTypeClass::PaveTile;
		cells->Add(node->Element);

		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
			Cell newcell = Adjacent_Cell(node->Element, dir);
			if (My_In_Radar(newcell)) {
				CellClass * newcellptr = &Map[newcell];
				if (newcellptr->Is_Tile_Clear() && newcellptr->Overlay == OVERLAY_NONE) {
					MapRegionClass::CellData & data = MapRegionClass::Get_Cell_Data(newcell);
					if (data.SpreadID != 1 && !data.Inviolate) {
						CellNode newnode;
						newnode.Element = newcell;
						newnode.Score = Get_Urban_Score(cell, newcell);
						Set_Cell_Data_Spread(newcell, 1);
						queue.Insert(newnode);
					}
				}
			}
		}

		processed++;
		node = queue.Extract_Min();
	}


	Rect bounds = Get_Cell_Bounding_Rect(*cells);

	// Remove the pavement again if the area is too small or too ragged.
	if (processed <= 100 || (double)(bounds.Width * bounds.Height) >= (double)cells->Count() * 1.6) {
		for (int j = cells->Count() - 1; j >= 0; j--) {
			Map[(*cells)[j]].ITType = ISOTILE_NONE;
		}
		delete cells;
		return(NULL);
	}

	// Leave out the cells at the edge, and reserve the others.
	for (int cell_index = cells->Count() - 1; cell_index >= 0; cell_index--) {
		Cell c = (*cells)[cell_index];
		for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
			Cell newcell = Adjacent_Cell(c, dir);
			if (My_In_Radar(newcell) && Map[newcell].ITType != IsometricTileTypeClass::PaveTile) {
				cells->Delete_Index(cell_index);
			}
		}
	}

	for (int k = 0; k < cells->Count(); k++) {
		MapRegionClass::CellData::Set_Inviolate((*cells)[k]);
	}

	// Place some different pavement tiles. From 4 on, they are 2x2 cells large.
	int patch_count = cells->Count() / 3;
	for (int i = 0; i < patch_count; i++) {
		Cell base = (*cells)[Pick_Random_UInt(0, cells->Count() - 1)];
		int tile_variant = Pick_Random_UInt(0, 6);

		bool place = true;
		if (tile_variant > 3) {
			for (int m = 0; m < 2; m++) {
				for (int n = 0; n < 2; n++) {
					Cell c(base.X + m, base.Y + n);
					if (!MapRegionClass::Get_Cell_Data(c).Inviolate || Map[c].ITType != IsometricTileTypeClass::PaveTile) {
						place = false;
					}
				}
			}
		}

		if (place) {
			Place_Tile((IsometricTileType)(IsometricTileTypeClass::MiscPaveTile + tile_variant), base, -1, -1);
		}
	}

	return(cells);
}


double MapGeneratorClass::Get_Urban_Score(const Cell & cell1, const Cell & cell2) const
{
	static const double _random_range = 3.0;

	int x = cell1.X - cell2.X;
	int y = cell1.Y - cell2.Y;
	double dist = std::max(abs(x), abs(y));
	return(RMG_RANDOM_DOUBLE(_random_range) + dist);
}


// Tiles in PavedRoads: 0 from west to east, 1 from north to south, 3 crossing, 5 and 7 junctions at
// the north and south end of a road, 9, 10, 12 and 13 long road ends in the west, east, south and
// north. Tiles in PavedRoadEnds: 0 to 3 for the ends in the east, north, west and south.
void MapGeneratorClass::Generate_Urban_Roads(const DynamicVectorClass<Cell> & cells)
{
	Rect bounds = Get_Cell_Bounding_Rect(cells);

	// Build the roads from west to east.
	if (bounds.Height > 5) {
		Cell start;
		start.Y = bounds.Y + 2;
		start.X = bounds.X;
		int remaining = bounds.Height - 2;

		while (remaining > 3) {

			Cell junction = Plan_Paved_Road_Junction(start, bounds, FACING_E);
			Cell end = Plan_Paved_Road(junction, bounds, FACING_E);

			if (end != Cell(0, 0) && start != Cell(0, 0) && (end.X - start.X) >= 6) {

				if (Can_Place_Paved_Road(Rect(junction.X - 4, junction.Y, 4, 3), false, false) && Pick_Random_UInt(0, 1)) {
					Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 9), junction - Cell(3, 0));
				} else {
					Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoadEnds + 2), junction);
				}

				for (int x = 0; x < end.X - junction.X - 1; x++) {
					Place_Tile(IsometricTileTypeClass::PavedRoads, junction + Cell(x + 1, 0));
				}

				if (Can_Place_Paved_Road(Rect(end.X, end.Y, 4, 3), false, false) && Pick_Random_UInt(0, 1)) {
					Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 10), end);
				} else {
					Place_Tile(IsometricTileTypeClass::PavedRoadEnds, end);
				}

				remaining -= 10;
				start.Y += 10;
			} else {
				start.Y += 2;
				remaining -= 2;
			}
		}
	}

	// Build the roads from north to south, with junctions where they meet the others.
	if (bounds.Width > 8) {

		int remaining = bounds.Height - 5;
		Cell start(bounds.X + 5, bounds.Y);

		while (remaining > 3) {

			Cell cursor = Plan_Paved_Road_Junction(start, bounds, FACING_S);
			Cell end = Plan_Paved_Road(cursor, bounds, FACING_S);

			if (end != Cell(0, 0) && start != Cell(0, 0) && (end.Y - start.Y) >= 6) {

				bool in_segment = false;
				bool initial = true;
				bool median_pending = false;
				bool median_flip = false;
				bool skip_tail = false;

				while (cursor.Y < end.Y) {

					// Start a piece of road.
					if (!in_segment) {
						Rect road_rect;
						Rect junction_rect;

						road_rect.Height = 2;
						junction_rect.Width = 3;
						road_rect.Width = 3;
						road_rect.X = cursor.X;
						road_rect.Y = cursor.Y;
						junction_rect.X = cursor.X;
						junction_rect.Y = cursor.Y - 3;
						junction_rect.Height = 4;

						if ((end.Y - cursor.Y) < 2) {
							skip_tail = true;
							break;
						}

						if (initial && Can_Place_Paved_Road(Rect(cursor.X, cursor.Y - 3, 3, 4), false, false) && Pick_Random_UInt(0, 1)) {
							Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 13), cursor - Cell(0, 3));
							in_segment = true;
						} else if (Can_Place_Paved_Road_Junction(junction_rect)) {
							Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 5), cursor - Cell(0, 3));
							Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 1), cursor);
							in_segment = true;
						} else if (Can_Place_Paved_Road(road_rect, false, false)) {
							Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoadEnds + 1), cursor);
							in_segment = true;
						}
					} else {

						// Continue it.
						if (Can_Place_Paved_Road(Rect(cursor.X, cursor.Y, 3, 1), false, false)) {

							Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 1), cursor);

							if (median_pending) {
								if (median_flip) {
									Place_Tile((IsometricTileType)(IsometricTileTypeClass::Medians + 5), cursor + Cell(1, 0));
									median_flip = false;
								} else {
									Place_Tile((IsometricTileType)(IsometricTileTypeClass::Medians + 4), cursor + Cell(1, 0));
								}
							}
						} else {

							// Something is in the way. Cross it if it is a road, or end this piece.
							Rect junction_rect(cursor.X, cursor.Y, 3, 4);

							if (median_pending) {
								Place_Tile((IsometricTileType)(IsometricTileTypeClass::Medians + 3), cursor + Cell(1, -1));
								median_pending = false;
							}

							if (Can_Place_Paved_Road_Junction(junction_rect)) {

								int bottom = end.Y;

								if ((bottom - cursor.Y) < 4) {
									Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 7), cursor);
									skip_tail = true;
									break;
								}

								if (Can_Place_Paved_Road(Rect(cursor.X, cursor.Y + 3, 3, 2), false, false)) {
									if ((bottom - cursor.Y) > 5) {
										median_pending = true;
										median_flip = true;
									}
								}

								Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 3), cursor);

								if (Can_Place_Paved_Road(Rect(cursor.X - 1, cursor.Y, 1, 3), true, false)) {
									Place_Tile((IsometricTileType)(IsometricTileTypeClass::Medians + 12), cursor - Cell(1, 0));
								}

								if (Can_Place_Paved_Road(Rect(cursor.X + 3, cursor.Y, 1, 3), true, false)) {
									Place_Tile((IsometricTileType)(IsometricTileTypeClass::Medians + 12), cursor + Cell(3, 0));
								}

								cursor.Y += 2;
							} else {

								Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoadEnds + 3), cursor - Cell(0, 1));

								CellClass * cellptr = &Map[cursor + Cell(1, -2)];

								if (cellptr->Is_Tile_Road_Median()) {
									while (cellptr->Is_Tile_Road_Median()) {
										cellptr->ITType = (IsometricTileType)(IsometricTileTypeClass::PavedRoads + 1);
										cellptr->SubTile = 1;
										cellptr = &cellptr->Adjacent_Cell(FACING_N);
									}
								}

								in_segment = false;
							}
						}
					}

					initial = false;
					cursor.Y++;
				}

				if (!skip_tail) {
					if (median_pending) {
						Place_Tile((IsometricTileType)(IsometricTileTypeClass::Medians + 3), cursor + Cell(1, -1));
					}

					if (Can_Place_Paved_Road(Rect(cursor.X, cursor.Y, 3, 4), false, false) && Pick_Random_UInt(0, 1)) {
						Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoads + 12), cursor);
					} else {
						Place_Tile((IsometricTileType)(IsometricTileTypeClass::PavedRoadEnds + 3), cursor);
					}
				}

				remaining -= 10;
				start.X += 10;
			} else {
				start.X += 2;
				remaining -= 2;
			}
		}
	}
}


void MapGeneratorClass::Generate_Urban_Buildings(const DynamicVectorClass<Cell> & cells)
{
	static char const * _names[] = {
		"CITY01",
		"CITY02",
		"CITY03",
		"CITY04",
		"CITY05",
		"CITY06",
		"CITY07",
		"CITY08",
		"CITY09",
		"CITY10",
		"CITY11",
		"CITY12",
		"CITY13",
		"CITY14",
		"CITY15",
		"CITY16",
		"CITY17",
		"CITY18",
		"CAHOSP"
	};

	int count = Pick_Random_UInt(cells.Count() / 20, cells.Count() / 10) / 2;
	int tries = 0;
	int placed = 0;

	DynamicVectorClass<char *> names;
	for (int i = 0; i < ARRAY_SIZE(_names); i++) {
		names.Add((char *&)_names[i]);
	}

	HouseClass * neutral = House_From_HousesType(HouseTypeClass::From_Name("Neutral"));

	if (count > 0) {
		while (true) {
			if (tries >= 2 * count || names.Count() <= 1) {
				break;
			}
			int name_index = Pick_Random_UInt(0, names.Count() - 1);
			StructType bindex = BuildingTypeClass::From_Name(names[name_index]);
			BuildingClass * building = new BuildingClass(BuildingTypes[bindex], neutral);

			int tries_here = 0;
			bool was_placed = false;
			while (!was_placed) {
				if (tries_here >= 60) {
					break;
				}

				Cell building_cell = cells[Pick_Random_UInt(0, cells.Count() - 1)];

				Cell const * list = building->Class->Occupy_List(true);
				bool ok = true;
				while (*list != REFRESH_EOL) {
					CellClass * cellptr = &Map[building_cell + *list];
					if (!cellptr->Is_Tile_Pavement() && !cellptr->Is_Tile_Misc_Pavement() || cellptr->Cell_Occupier() != NULL || cellptr->Land_Type() == LAND_ROCK || !Map.In_Local_Radar(cellptr)) {
						ok = false;
					}
					list++;
					if (!ok) break;
				}

				if (ok) {
					if (building->Unlimbo(Coord(building_cell, 0))) {

						double condition_red_chance = ConditionRedChances[SeedData.Biome];
						double condition_yellow_chance = ConditionYellowChances[SeedData.Biome];

						double health_ratio = 1.0;
						if (Random_Fraction() < condition_red_chance) {
							health_ratio = Rule->ConditionRed;
						} else if (Random_Fraction() < condition_yellow_chance) {
							health_ratio = Rule->ConditionYellow;
						}
						building->Strength = building->Class->MaxStrength * health_ratio;

						building->Mark(MARK_CHANGE);

						was_placed = true;
						placed++;
						// Place only one hospital.
						if (name_index > 17) {
							names.Delete_Index(name_index);
						}
					}
				}
				tries_here++;
			}

			if (!was_placed) {
				delete building;
			}

			tries++;
			if (placed >= count) {
				break;
			}
		}
	}
}


void MapGeneratorClass::Generate_Urban_Units(const DynamicVectorClass<Cell> & cells)
{
	static char const * _names[] = {
		"CIV1",
		"CIV2",
		"CIV3",
		"PICK",
		"WINI",
		"BUS",
		"CAR"
	};

	static int _max_counts[BIOME_COUNT] = {
		4,	// Tundra
		6,	// Taiga
		6,	// Temperate
		3,	// Desert
		2	// Mutated
	};

	HouseClass * neutral = House_From_HousesType(HouseTypeClass::From_Name("Neutral"));
	int count = Pick_Random_UInt(1, _max_counts[SeedData.Biome]);

	int tries = 0;
	int placed = 0;

	if (count > 0) {
		while (true) {
			if (tries >= 2 * count) {
				break;
			}

			int unit_index = Pick_Random_UInt(0, ARRAY_SIZE(_names) - 1);
			FootClass * foot = NULL;
			if (unit_index <= 2) {
				foot = new InfantryClass(InfantryTypes[InfantryTypeClass::From_Name(_names[unit_index])], neutral);
			} else {
				foot = new UnitClass(UnitTypes[UnitTypeClass::From_Name(_names[unit_index])], neutral);
			}

			int tries_here = 0;
			bool was_placed = false;
			while (!was_placed) {
				if (tries_here >= 60) {
					break;
				}
				Cell unit_cell = cells[Pick_Random_UInt(0, cells.Count() - 1)];
				if (Map.In_Local_Radar(unit_cell) && Map[unit_cell].Cell_Occupier() == NULL) {
					if (foot->Unlimbo(Coord(unit_cell), (Dir256)(Pick_Random_UInt(FACING_FIRST, FACING_COUNT - 1) * DIR_STEP_8))) {

						double condition_red_chance = ConditionRedChances[SeedData.Biome];
						double condition_yellow_chance = ConditionYellowChances[SeedData.Biome];

						double health_ratio = 1.0;
						if (Random_Fraction() < condition_red_chance) {
							health_ratio = Rule->ConditionRed;
						} else if (Random_Fraction() < condition_yellow_chance) {
							health_ratio = Rule->ConditionYellow;
						}
						foot->Strength = foot->TClass->MaxStrength * health_ratio;

						foot->Mark(MARK_CHANGE);
						was_placed = true;
						placed++;
					}
				}
				tries_here++;
			}

			if (!was_placed) {
				delete foot;
			}

			tries++;
			if (placed >= count) {
				break;
			}
		}
	}
}


bool MapGeneratorClass::Is_Area_Cliff_Free(const Cell & cell)
{
	int yy = cell.Y;
	int xx = cell.X;

	int xmin = xx - 7;
	int ymin = yy - 7;
	int xmax = xx + 7;
	int ymax = yy + 7;

	for (int x = xmin; x < xmax; x++) {
		for (int y = ymin; y < ymax; y++) {
			if (Map[Cell(x, y)].Is_Tile_Cliff()) {
				return(false);
			}
		}
	}
	return(true);
}


/// <summary>
/// The region of the cells is always changed, by default to -1.
/// </summary>
/// <param name="height">Level of the ground at the top of the slope or cliff. -1 keeps the height
/// of the cells.</param>
void MapGeneratorClass::Place_Tile(IsometricTileType ittype, const Cell & cell, int region, int height)
{
	IsometricTileTypeClass * itype = IsometricTileTypes[ittype];
	IsoTileSet * set = (IsoTileSet *)itype->Get_Image_Data();
	if (set != NULL) {
		for (int y = 0; y < itype->Height; y++) {
			for (int x = 0; x < itype->Width; x++) {
				Cell ncell = cell + Cell(x, y);
				if (My_In_Radar(ncell)) {
					CellClass * cptr = &Map[ncell];
					int subtile = itype->SubTile_Index(x, y);
					IsoTileRecord const * record = set->Fetch_Record_Pointer_Unsafe(subtile);
					if (record != NULL) {
						cptr->ITType = itype->HeapID;
						cptr->SubTile = subtile;
						if (height != -1) {
							cptr->Height = height + record->Height - 4;
						}
						cptr->Ramp = record->RampType;
						MapRegionClass::CellData::Set_Region(ncell, region);
					}
				}
			}
		}
	}
}


// Returns a cell where a road in the direction dir can start, or Cell(0, 0).
Cell MapGeneratorClass::Plan_Paved_Road_Junction(Cell const & cell, Rect const & rect, FacingType dir)
{
	Cell wcell = cell;

	int margin_x = 0;
	int margin_y = 0;
	int margin_width = 0;
	int margin_height = 0;
	Rect tile_size(0, 0, 0, 0);

	bool south = dir == FACING_S;

	if (dir == FACING_E) {
		tile_size = Rect(0, 0, 1, 3);
		margin_y = -3;
		margin_height = 6;
	} else {
		tile_size = Rect(0, 0, 3, 1);
		margin_x = -3;
		margin_width = 6;
	}

	while (true) {
		if (!(wcell.X < rect.X + rect.Width && wcell.Y < rect.Y + rect.Height)) return(Cell(0, 0));
		if (Map[wcell].ITType == IsometricTileTypeClass::PaveTile) {
			break;
		}
		wcell = Adjacent_Cell(wcell, dir);
	}

	while (true) {
		if (!(wcell.X < rect.X + rect.Width && wcell.Y < rect.Y + rect.Height)) return(Cell(0, 0));
		if (Can_Place_Paved_Road(Rect(margin_x + wcell.X, margin_y + wcell.Y, margin_width + tile_size.Width, margin_height + tile_size.Height), south, south)) {
			break;
		}
		wcell = Adjacent_Cell(wcell, dir);
	}

	int length = std::max(wcell.Y - cell.Y, wcell.X - cell.X);
	if (length > 0) {
		int shorten = Pick_Random_UInt(0, length);
		while (shorten > 0) {
			Cell back = Adjacent_Cell(wcell, Facing_Sub(dir, FACING_180));
			if (!Can_Place_Paved_Road(Rect(margin_x + back.X, margin_y + back.Y, margin_width + tile_size.Width, margin_height + tile_size.Height), false, false)) break;
			wcell = back;
			shorten--;
		}
	}

	return(wcell);
}


// Returns the last cell of a road that starts at cell.
Cell MapGeneratorClass::Plan_Paved_Road(Cell const & cell, Rect const & rect, FacingType dir)
{
	bool south = dir == FACING_S;
	Cell wcell = cell;

	Rect margins(0, 0, 0, 0);
	Rect tile_size(0, 0, 0, 0);

	if (dir == FACING_E) {
		tile_size = Rect(0, 0, 1, 3);
		margins.Y = -3;
		margins.Height = 6;
	} else {
		tile_size = Rect(0, 0, 3, 1);
		margins.X = -3;
		margins.Width = 6;
	}

	while (true) {
		if (!(wcell.X < rect.X + rect.Width + 1 && wcell.Y < rect.Y + rect.Height + 1)) break;
		if (!Can_Place_Paved_Road(Rect(margins.X + wcell.X, margins.Y + wcell.Y, margins.Width + tile_size.Width, margins.Height + tile_size.Height), south, south)) {
			break;
		}
		wcell = Adjacent_Cell(wcell, dir);
	}

	wcell = Adjacent_Cell(wcell, Facing_Sub(dir, FACING_180));

	int length = std::max(wcell.X - cell.X, wcell.Y - cell.Y);
	if (length > 6) {
		int shorten = Pick_Random_UInt(0, 3);
		while (shorten > 0) {
			Cell back = Adjacent_Cell(wcell, Facing_Sub(dir, FACING_180));
			shorten--;
			wcell = back;
		}
	}

	return(wcell);
}


bool MapGeneratorClass::Is_Cell_Area_Clear(Rect const & rect, bool check_data)
{
	if (My_In_Radar(Cell(rect.X, rect.Y)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1, rect.Y)) &&
		My_In_Radar(Cell(rect.X, rect.Y + rect.Height - 1)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1,rect.Y + rect.Height - 1))) {
		for (int y = rect.Y; y < rect.Y + rect.Height; y++) {
			for (int x = rect.X; x < rect.X + rect.Width; x++) {
				CellClass *cptr = &Map[Cell(x,y)];
				if (!cptr->Is_Tile_Clear()) {
					return(false);
				}
				if (check_data && !MapRegionClass::CellData::Is_Not_Inviolate(cptr->CellID)) {
					return(false);
				}
				if (cptr->Overlay != OVERLAY_NONE) {
					return(false);
				}
			}
		}
		return(true);
	}
	return(false);
}


bool MapGeneratorClass::Can_Place_Paved_Road(Rect const & rect, bool overlap_road, bool overlap_road_end)
{
	if (My_In_Radar(Cell(rect.X, rect.Y)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1, rect.Y)) &&
		My_In_Radar(Cell(rect.X, rect.Y + rect.Height - 1)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1, rect.Y + rect.Height - 1))) {

		for (int y = rect.Y; y < rect.Y + rect.Height; y++) {
			for (int x = rect.X; x < rect.X + rect.Width; x++) {
				CellClass * cptr = &Map[Cell(x, y)];
				if (cptr->Is_Tile_Paved_Road()) {
					if (!overlap_road) {
						return(false);
					}
				} else if (cptr->Is_Tile_Paved_Road_End()) {
					if (!overlap_road_end) {
						return(false);
					}
				} else if (!cptr->Is_Tile_Clear() && !cptr->Is_Tile_Misc_Pavement() && !cptr->Is_Tile_Pavement()) {
					return(false);
				}
			}
		}
		return(true);
	}
	return(false);
}


bool MapGeneratorClass::Can_Place_Paved_Road_End(Rect const & rect, bool overlap_road)
{
	if (My_In_Radar(Cell(rect.X, rect.Y)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1, rect.Y)) &&
		My_In_Radar(Cell(rect.X, rect.Y + rect.Height - 1)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1, rect.Y + rect.Height - 1))) {

		int height = Map[Cell(rect.X, rect.Y)].Height;

		for (int y = rect.Y; y < rect.Y + rect.Height; y++) {
			for (int x = rect.X; x < rect.X + rect.Width; x++) {
				CellClass * cptr = &Map[Cell(x, y)];
				if (cptr->Height != height) {
					return(false);
				}
				if (cptr->Is_Tile_Paved_Road() || cptr->Is_Tile_Paved_Road_End()) {
					if (!overlap_road) {
						return(false);
					}
				} else if (!cptr->Is_Tile_Clear() && !cptr->Is_Tile_Misc_Pavement() && !cptr->Is_Tile_Pavement()) {
					return(false);
				}
			}
		}
		return(true);
	}
	return(false);
}


Rect MapGeneratorClass::Get_Cell_Bounding_Rect(const DynamicVectorClass<Cell> & cells)
{
	Cell cmin;
	Cell cmax;
	cmin.X = 999;
	cmax.X = 0;
	cmin.Y = 999;
	cmax.Y = 0;
	for (int i = cells.Count() - 1; i >= 0; i--) {
		Cell cell = cells[i];
		cmin.X = std::min(cell.X, cmin.X);
		cmin.Y = std::min(cell.Y, cmin.Y);
		cmax.X = std::max(cell.X, cmax.X);
		cmax.Y = std::max(cell.Y, cmax.Y);
	}
	return(Rect(cmin.X, cmin.Y, (cmax.X - cmin.X) + 1, (cmax.Y - cmin.Y) + 1));
}


bool MapGeneratorClass::Can_Place_Paved_Road_Junction(Rect & rect)
{
	if (My_In_Radar(Cell(rect.X, rect.Y)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1, rect.Y)) &&
		My_In_Radar(Cell(rect.X, rect.Y + rect.Height - 1)) &&
		My_In_Radar(Cell(rect.X + rect.Width - 1,rect.Y + rect.Height - 1))) {

		for (int y = rect.Y; y < rect.Y + 3; y++) {
			for (int x = rect.X; x < rect.X + 3; x++) {
				CellClass * cptr = &Map[Cell(x, y)];
				if ((cptr->ITType < IsometricTileTypeClass::PavedRoads || cptr->ITType > IsometricTileTypeClass::PavedRoads + 1) && !cptr->Is_Tile_Road_Median()) {
					return(false);
				}
			}
		}
		for (int x = rect.X; x < rect.X + 3; x++) {
			CellClass * cptr = &Map[Cell(x, rect.Y + 3)];
			if (!cptr->Is_Tile_Pavement() && !cptr->Is_Tile_Clear() && !cptr->Is_Tile_Misc_Pavement()) {
				return(false);
			}
		}
		return(true);
	}
	return(false);
}


void MapGeneratorClass::Generate_Urban_Pavement(DynamicVectorClass<Cell> & cells)
{
	Rect sizes[5] = {
		Rect(0, 0, 6, 4),
		Rect(0, 0, 4, 6),
		Rect(0, 0, 4, 4),
		Rect(0, 0, 4, 2),
		Rect(0, 0, 2, 4)
	};

	int count = cells.Count() / 50;
	int placed = 0;

	for (int tries = 0; tries < 10 * count && placed < count; tries++) {
		Cell cell = cells[Pick_Random_UInt(0, cells.Count() - 1)];
		int size = 0;
		bool place = false;
		Rect area(cell.X, cell.Y, 0, 0);
		while (true) {
			if (size >= 5) {
				break;
			}
			area.Width = sizes[size].Width;
			area.Height = sizes[size].Height;
			if (Can_Place_Misc_Pavement(area)) {
				place = true;
			}
			size++;
			if (place) {
				break;
			}
		}
		if (place) {
			IsometricTileType tile = (IsometricTileType)(Pick_Random_UInt(0, 5) + IsometricTileTypeClass::MiscPaveTile + 8);
			for (int y = 0; y < area.Height / 2; y++) {
				for (int x = 0; x < area.Width / 2; x++) {
					Place_Tile(tile, Cell(area.X + 2 * x, area.Y + 2 * y));
				}
			}
			placed++;
		}
	}
}


bool MapGeneratorClass::Can_Place_Misc_Pavement(Rect const & rect)
{
	if (My_In_Radar(Cell(rect.X, rect.Y)) &&
		My_In_Radar(Cell((rect.X - 1) + rect.Width, rect.Y)) &&
		My_In_Radar(Cell(rect.X, (rect.Y - 1) + rect.Height)) &&
		My_In_Radar(Cell((rect.X - 1) + rect.Width, (rect.Y - 1) + rect.Height))) {

		for (int y = rect.Y; y < rect.Y + rect.Height; y++) {
			for (int x = rect.X; x < rect.X + rect.Width; x++) {
				CellClass *cptr = &Map[Cell(x,y)];
				IsometricTileType itype = cptr->ITType;
				if (!cptr->Is_Tile_Pavement() && (itype < IsometricTileTypeClass::MiscPaveTile || itype > IsometricTileTypeClass::MiscPaveTile + 7)) {
					return(false);
				}
				if (cptr->Cell_Occupier() != NULL) {
					return(false);
				}
			}
		}
		return(true);
	}
	return(false);
}


/// <summary>
/// Only for tiles that go on clear ground or on ramps.
/// </summary>
/// <param name="collision">Also check for cells that were reserved with Mark_Tile.</param>
/// <param name="in_map">All cells of the tile must be on the map.</param>
bool MapGeneratorClass::Can_Place_Tile(IsometricTileType ittype, Cell const & cell, bool collision, bool in_map)
{
	IsometricTileTypeClass * itype = IsometricTileTypes[ittype];
	IsoTileSet * set = (IsoTileSet *)itype->Get_Image_Data();
	if (set != NULL) {
		for (int y = 0; y < itype->Height; y++) {
			for (int x = 0; x < itype->Width; x++) {
				Cell ncell = cell + Cell(x, y);
				if (My_In_Radar(ncell)) {
					CellClass * cptr = &Map[ncell];
					int subtile = itype->SubTile_Index(x, y);
					IsoTileRecord const * record = set->Fetch_Record_Pointer_Unsafe(subtile);
					if (record != NULL) {
						if ((!cptr->Is_Tile_Clear() && !cptr->Is_Tile_Ramp()) || cptr->Ramp != record->RampType || collision && MapRegionClass::Get_Cell_Data(ncell).TilePlaced) {
							return(false);
						}
					}
				} else if (in_map) {
					return(false);
				}
			}
		}
	}
	return(true);
}


void MapGeneratorClass::Remove_Tile(IsometricTileType ittype, Cell const & cell)
{
	IsometricTileTypeClass * itype = IsometricTileTypes[ittype];
	IsoTileSet * set = (IsoTileSet *)itype->Get_Image_Data();
	if (set != NULL) {
		for (int y = 0; y < itype->Height; y++) {
			for (int x = 0; x < itype->Width; x++) {
				Cell ncell = cell + Cell(x, y);
				if (My_In_Radar(ncell)) {
					CellClass * cptr = &Map[ncell];
					int subtile = itype->SubTile_Index(x, y);
					IsoTileRecord const * record = set->Fetch_Record_Pointer_Unsafe(subtile);
					if (record != NULL) {
						cptr->ITType = TILE_NONE;
						cptr->SubTile = 0;
					}
				}
			}
		}
	}
}


// Reserves the cells of a tile, or releases them. See Can_Place_Tile.
void MapGeneratorClass::Mark_Tile(IsometricTileType ittype, Cell const & cell, bool placed)
{
	IsometricTileTypeClass * itype = IsometricTileTypes[ittype];
	IsoTileSet * set = (IsoTileSet *)itype->Get_Image_Data();
	if (set != NULL) {
		for (int y = 0; y < itype->Height; y++) {
			for (int x = 0; x < itype->Width; x++) {
				Cell ncell = cell + Cell(x, y);
				if (My_In_Radar(ncell)) {
					int subtile = itype->SubTile_Index(x, y);
					IsoTileRecord const * record = set->Fetch_Record_Pointer_Unsafe(subtile);
					if (record != NULL) {
						MapRegionClass::Get_Cell_Data(ncell).TilePlaced = placed;
					}
				}
			}
		}
	}
}


void MapGeneratorClass::Generate_Rural_Areas(void)
{
	Init_Dirt_Roads();

	int count = (SeedData.Cities + 0.49) * 2;
	int tries = 0;
	int placed = 0;

	while (true) {
		if (placed >= count) {
			break;
		}
		Cell cell;
		cell.X = 0;
		cell.Y = 0;
		int tries_here = 0;
		while (true) {
			cell = MapRegionClass::Pick_Random_Clear_Map_Cell();
			if (++tries_here >= 20) break;
			if (MapRegionClass::CellData::Is_Not_Inviolate(cell) && Can_Place_Paved_Road(Rect(cell.X - 4, cell.Y - 4, 8, 8), false, false) && Map.In_Local_Radar(cell)) {
				break;
			}
		}

		if (tries_here != 20) {
			if (Generate_Rural_Roads(cell)) {
				Generate_Rural_Buildings(cell);
				Generate_Rural_Units(cell);
				placed++;
			}
		}

		tries++;
		if (tries >= 10) {
			break;
		}
	}
}


void MapGeneratorClass::Generate_Rural_Buildings(const Cell & cell)
{
	static char const * _names[] = {
		"ABAN01",
		"ABAN02",
		"ABAN03",
		"ABAN04",
		"ABAN05",
		"ABAN06",
		"ABAN07",
		"ABAN08",
		"ABAN09",
		"ABAN10",
		"ABAN11",
		"ABAN12",
		"ABAN13",
		"ABAN14",
		"ABAN15",
		"CA0001",
		"CA0002",
		"CA0003",
		"CA0004",
		"CA0005",
		"CA0006",
		"CA0007",
		"CA0008",
		"CA0009",
		"CA0010",
		"CA0011",
		"CA0012",
		"CA0013",
		"CA0014",
		"CA0015",
		"CA0016",
		"CA0017",
		"CA0018",
		"CA0019",
		"CA0020",
		"CA0021"
	};

	int count = Pick_Random_UInt(8, 12);
	int tries = 0;
	int placed = 0;

	int height = Map[cell].Height;

	int min_building = 0;
	int max_building = ARRAY_SIZE(_names) - 1;
	if (SeedData.Biome == BIOME_DESERT || SeedData.Biome == BIOME_TEMPERATE || SeedData.Biome == BIOME_MUTATED) {
		min_building = 15;	// No ABAN buildings.
	}

	DynamicVectorClass<char *> names;
	for (int i = 0; i < ARRAY_SIZE(_names); i++) {
		names.Add((char *&)_names[i]);
	}

	HouseClass * neutral = House_From_HousesType(HouseTypeClass::From_Name("Neutral"));

	if (count > 0) {
		while (true) {
			if (tries >= 2 * count) {
				break;
			}
			int name_index = Pick_Random_UInt(min_building, max_building);
			StructType bindex = BuildingTypeClass::From_Name(names[name_index]);
			if (bindex != STRUCT_NONE) {
				BuildingClass * building = new BuildingClass(BuildingTypes[bindex], neutral);

				int tries_here = 0;
				bool was_placed = false;
				while (!was_placed) {
					if (tries_here >= 60) {
						break;
					}

					Cell building_cell = cell + Cell(Pick_Random_UInt(0, 14) - 7, Pick_Random_UInt(0, 14) - 7);

					Cell const * list = building->Class->Occupy_List(true);
					bool ok = true;
					while (*list != REFRESH_EOL) {
						CellClass * cellptr = &Map[building_cell + *list];
						if (cellptr->Cell_Occupier() != NULL || !cellptr->Is_Tile_Clear() || cellptr->Height != height || cellptr->Land_Type() == LAND_ROCK || !Map.In_Local_Radar(cellptr)) {
							ok = false;
						}
						list++;
						if (!ok) break;
					}

					if (ok) {
						if (building->Unlimbo(Coord(building_cell, 0))) {
							was_placed = true;
							placed++;
							names.Delete_Index(name_index);
							max_building--;
						}
					}
					tries_here++;
				}

				if (!was_placed) {
					delete building;
				}

				tries++;
				if (placed >= count) {
					break;
				}
			}
		}
	}
}


void MapGeneratorClass::Generate_Rural_Units(const Cell & cell)
{
	static char const * _names[] = {
		"CIV1",
		"CIV2",
		"CIV3",
		"PICK",
		"WINI",
		"CAR"
	};

	static int _max_counts[BIOME_COUNT] = {
		4,	// Tundra
		6,	// Taiga
		6,	// Temperate
		3,	// Desert
		1	// Mutated
	};

	HouseClass * neutral = House_From_HousesType(HouseTypeClass::From_Name("Neutral"));
	int count = Pick_Random_UInt(1, _max_counts[SeedData.Biome]);

	int tries = 0;
	int placed = 0;

	while (placed < count) {
		if (tries >= 2 * count) {
			break;
		}

		int name_index = Pick_Random_UInt(0, ARRAY_SIZE(_names) - 1);
		FootClass * foot = NULL;
		if (name_index <= 2) {
			foot = new InfantryClass(InfantryTypes[InfantryTypeClass::From_Name(_names[name_index])], neutral);
		} else {
			foot = new UnitClass(UnitTypes[UnitTypeClass::From_Name(_names[name_index])], neutral);
		}

		int tries_here = 0;
		bool was_placed = false;
		while (!was_placed) {
			if (tries_here >= 60) {
				break;
			}
			Cell unit_cell = cell + Cell(Pick_Random_UInt(0, 16) - 8, Pick_Random_UInt(0, 16) - 8);
			if (Map.In_Local_Radar(unit_cell) && Map[unit_cell].Cell_Occupier() == NULL) {
				if (foot->Unlimbo(Coord(unit_cell), (Dir256)(Pick_Random_UInt(FACING_FIRST, FACING_COUNT - 1) * DIR_STEP_8))) {

					double condition_red_chance = ConditionRedChances[SeedData.Biome];
					double condition_yellow_chance = ConditionYellowChances[SeedData.Biome];

					double health_ratio = 1.0;
					if (Random_Fraction() < condition_red_chance) {
						health_ratio = Rule->ConditionRed;
					} else if (Random_Fraction() < condition_yellow_chance) {
						health_ratio = Rule->ConditionYellow;
					}
					foot->Strength = foot->TClass->MaxStrength * health_ratio;

					foot->Mark(MARK_CHANGE);
					was_placed = true;
					placed++;
				}
			}
			tries_here++;
		}

		if (!was_placed) {
			delete foot;
		}

		tries++;
	}
}


/// <summary>
/// Call Init_Dirt_Roads first. Returns false if no road fits here.
/// </summary>
bool MapGeneratorClass::Generate_Rural_Roads(const Cell & cell)
{
	std::deque<DirtRoadNode> queue;

	int processed = 0;

	int attempt = 0;
	unsigned int random_offset = Pick_Random_UInt(0, 10);
	IsometricTileType junction;
	while (true) {
		junction = (IsometricTileType)(IsometricTileTypeClass::DirtRoadJunction + (int)(random_offset + attempt) % DIRT_ROAD_JUNCTION_COUNT);
		if (Can_Place_Tile(junction, cell, false, false)) {
			break;
		}
		if (++attempt >= 11) {
			return(false);
		}
	}

	DirtRoadNode root(junction, cell, ISOTILE_NONE, cell, -1);
	queue.push_back(root);

	while ((int)queue.size() < 1020) {
		bool success = true;
		DirtRoadNode node = queue.front();

		int child_count = 0;
		DirtRoadNode * children = NULL;

		if (node.Tile != ISOTILE_NONE) {

			if (node.CapTile != ISOTILE_NONE) {
				Mark_Tile(node.CapTile, node.CapOrigin, false);
			}
			Place_Tile(node.Tile, node.Origin);

			DirtRoadTile & tile = DirtRoadTiles[Dirt_Road_Tile_Index(node.Tile)];

			// Find a tile for each open link, and a road end that is used if the tile has to be
			// removed.
			if (tile.Count > 1) {
				int link_count = tile.Count - (node.BackLinkIndex != -1);
				children = new DirtRoadNode[link_count];
				if (children != NULL) {
					DirtRoadNode * child = children;
					for (int link_index = 0; link_index < tile.Count; link_index++) {
						if (link_index != node.BackLinkIndex) {
							DirtRoadLink link = tile.Links[link_index];
							FacingType reverse = Facing_Sub(link.Facing, FACING_180);

							Cell connection = Adjacent_Cell(node.Origin + link.Offset, link.Facing);
							int cap_link = 0;
							if (Find_Dirt_Road_Tile(reverse, connection, 1, child->CapTile, child->CapOrigin, cap_link)) {
								if (!Find_Dirt_Road_Tile(reverse, connection, 4, child->Tile, child->Origin, child->BackLinkIndex)) {
									child->BackLinkIndex = cap_link;
								} else {
									Mark_Tile(child->Tile, child->Origin, true);
								}
								Mark_Tile(child->CapTile, child->CapOrigin, true);
								child_count++;
								child++;
							} else {
								success = false;
								break;
							}
						}
					}
				}
			}
		}

		if (success && node.Tile != ISOTILE_NONE) {

			// All links continue, so add their next tiles to the queue.
			if (children != NULL) {
				DirtRoadNode * src = children;
				for (int j = 0; j < child_count; j++) {
					queue.push_back(*src);
					src++;
				}
			}
		} else {

			// One link had no room, so remove the tile again and end the road here.
			if (node.Tile != ISOTILE_NONE) {
				Remove_Tile(node.Tile, node.Origin);
				DirtRoadNode * undo = children;
				while (child_count > 0) {
					if (undo->Tile != ISOTILE_NONE) {
						Mark_Tile(undo->Tile, undo->Origin, false);
					}
					if (undo->CapTile != ISOTILE_NONE) {
						Mark_Tile(undo->CapTile, undo->CapOrigin, false);
					}
					undo++;
					--child_count;
				}
			}
			if (node.CapTile != ISOTILE_NONE) {
				Place_Tile(node.CapTile, node.CapOrigin);
			}
		}

		if (children != NULL) {
			delete[] children;
		}

		queue.pop_front();
		processed++;
		if (queue.empty()) {
			return(processed > 1);
		}
	}

	// The network is large enough. End all open roads.
	while (!queue.empty()) {
		DirtRoadNode node = queue.front();
		Place_Tile(node.CapTile, node.CapOrigin);
		queue.pop_front();
	}
	return(processed > 1);
}

// These are indexes into DirtRoadTiles, sorted by the direction and the number of links.
// --- FACING 0 (NORTH) ---
static int Road_N_1Way[] = {95, 96, 97};
static int Road_N_2Way[] = {0, 1, 2, 3, 4, 5, 11, 84, 85, 86, 87, 88, 89, 90, 91, 98, 99};
static int Road_N_3Way[] = {24, 26, 27};
static int Road_N_4Way[] = {28};

// --- FACING 1 (NORTHEAST) ---
static int Road_NE_1Way[] = {45, 46, 47};
static int Road_NE_2Way[] = {0, 6, 7, 8, 9, 10, 11, 35, 36, 37, 38, 39, 40, 41, 48, 49};
static int Road_NE_3Way[] = {29, 31, 32, 34};
static int Road_NE_4Way[] = {33};

// --- FACING 2 (EAST) ---
static int Road_E_1Way[] = {62, 63, 64};
static int Road_E_2Way[] = {1, 6, 12, 13, 14, 15, 51, 52, 53, 54, 55, 56, 57, 58, 65, 66};
static int Road_E_3Way[] = {24, 25, 27, 34};
static int Road_E_4Way[] = {28};

// --- FACING 3 (SOUTHEAST) ---
static int Road_SE_1Way[] = {78, 79, 80};
static int Road_SE_2Way[] = {2, 7, 12, 16, 17, 18, 68, 69, 70, 71, 72, 73, 74, 81, 82};
static int Road_SE_3Way[] = {29, 30, 32};
static int Road_SE_4Way[] = {33};

// --- FACING 4 (SOUTH) ---
static int Road_S_1Way[] = {92, 93, 94};
static int Road_S_2Way[] = {8, 13, 16, 19, 20, 21, 84, 85, 86, 87, 88, 89, 90, 91, 98, 99};
static int Road_S_3Way[] = {24, 25, 26};
static int Road_S_4Way[] = {28};

// --- FACING 5 (SOUTHWEST) ---
static int Road_SW_1Way[] = {42, 43, 44};
static int Road_SW_2Way[] = {3, 14, 17, 19, 22, 35, 36, 37, 38, 39, 40, 41, 48, 49};
static int Road_SW_3Way[] = {29, 30, 31};
static int Road_SW_4Way[] = {33};

// --- FACING 6 (WEST) ---
static int Road_W_1Way[] = {59, 60, 61};
static int Road_W_2Way[] = {4, 9, 18, 20, 23, 51, 52, 53, 54, 55, 56, 57, 58, 65, 66};
static int Road_W_3Way[] = {25, 26, 27, 34};
static int Road_W_4Way[] = {28};

// --- FACING 7 (NORTHWEST) ---
static int Road_NW_1Way[] = {75, 76, 77};
static int Road_NW_2Way[] = {5, 10, 15, 21, 22, 23, 68, 69, 70, 71, 72, 73, 74, 81, 82};
static int Road_NW_3Way[] = {30, 31, 32};
static int Road_NW_4Way[] = {33};

static int * RoadTileLibrary[FACING_COUNT][4] = {
	{ Road_N_1Way,  Road_N_2Way,  Road_N_3Way,  Road_N_4Way  }, // North
	{ Road_NE_1Way, Road_NE_2Way, Road_NE_3Way, Road_NE_4Way }, // North-East
	{ Road_E_1Way,  Road_E_2Way,  Road_E_3Way,  Road_E_4Way  }, // East
	{ Road_SE_1Way, Road_SE_2Way, Road_SE_3Way, Road_SE_4Way }, // South-East
	{ Road_S_1Way,  Road_S_2Way,  Road_S_3Way,  Road_S_4Way  }, // South
	{ Road_SW_1Way, Road_SW_2Way, Road_SW_3Way, Road_SW_4Way }, // South-West
	{ Road_W_1Way,  Road_W_2Way,  Road_W_3Way,  Road_W_4Way  }, // West
	{ Road_NW_1Way, Road_NW_2Way, Road_NW_3Way, Road_NW_4Way }  // North-West
};

static int RoadTileCounts[FACING_COUNT][4] = {
	{ ARRAY_SIZE(Road_N_1Way),  ARRAY_SIZE(Road_N_2Way),  ARRAY_SIZE(Road_N_3Way),  ARRAY_SIZE(Road_N_4Way)  }, // N
	{ ARRAY_SIZE(Road_NE_1Way), ARRAY_SIZE(Road_NE_2Way), ARRAY_SIZE(Road_NE_3Way), ARRAY_SIZE(Road_NE_4Way) }, // NE
	{ ARRAY_SIZE(Road_E_1Way),  ARRAY_SIZE(Road_E_2Way),  ARRAY_SIZE(Road_E_3Way),  ARRAY_SIZE(Road_E_4Way)  }, // E
	{ ARRAY_SIZE(Road_SE_1Way), ARRAY_SIZE(Road_SE_2Way), ARRAY_SIZE(Road_SE_3Way), ARRAY_SIZE(Road_SE_4Way) }, // SE
	{ ARRAY_SIZE(Road_S_1Way),  ARRAY_SIZE(Road_S_2Way),  ARRAY_SIZE(Road_S_3Way),  ARRAY_SIZE(Road_S_4Way)  }, // S
	{ ARRAY_SIZE(Road_SW_1Way), ARRAY_SIZE(Road_SW_2Way), ARRAY_SIZE(Road_SW_3Way), ARRAY_SIZE(Road_SW_4Way) }, // SW
	{ ARRAY_SIZE(Road_W_1Way),  ARRAY_SIZE(Road_W_2Way),  ARRAY_SIZE(Road_W_3Way),  ARRAY_SIZE(Road_W_4Way)  }, // W
	{ ARRAY_SIZE(Road_NW_1Way), ARRAY_SIZE(Road_NW_2Way), ARRAY_SIZE(Road_NW_3Way), ARRAY_SIZE(Road_NW_4Way) }  // NW
};


bool MapGeneratorClass::Find_Dirt_Road_Tile(FacingType facing, Cell const & target_cell, int max_connections, IsometricTileType & out_ittype, Cell & out_origin, int & out_link_index)
{
	int current_conn_count;
	int initial_conn_count;

	initial_conn_count = current_conn_count = 1;

	if (max_connections > 1) {
		double roll = Sample_Truncated_Normal(2.0, 0.5, 2.0, max_connections);
		initial_conn_count = current_conn_count = roll;
	}

	while (true) {
		// If no tile with this number of links fits, try the other numbers.
		int tile_count = RoadTileCounts[facing][current_conn_count - 1];
		int * tile_list = RoadTileLibrary[facing][current_conn_count - 1];

		int start_index;
		if (current_conn_count == 2 && Random_Fraction() < 0.7) {
			// Prefer the straight roads. They are at the end of the lists.
			start_index = Pick_Random_UInt(7, tile_count - 1);
		} else {
			start_index = Pick_Random_UInt(0, tile_count - 1);
		}

		for (int i = 0; i < tile_count; i++) {
			DirtRoadTile & tile = DirtRoadTiles[tile_list[(i + start_index) % tile_count]];
			int link_index;
			for (link_index = 0; link_index < tile.Count; link_index++) {
				if (tile.Links[link_index].Facing == facing) {
					break;
				}
			}
			DirtRoadLink link;
			link.Offset = tile.Links[link_index].Offset;
			Cell origin = target_cell - link.Offset;
			if (Can_Place_Tile(tile.ITType, origin, 1, 1)) {
				DirtRoadLink link2;
				link2.Offset = tile.Links[link_index].Offset;
				out_origin = target_cell - link2.Offset;
				out_ittype = tile.ITType;
				out_link_index = link_index;
				return(true);
			}
		}

		current_conn_count = (current_conn_count + 1) % (max_connections + 1);
		if (current_conn_count == 0) {
			current_conn_count = 1;
		}

		if (current_conn_count == initial_conn_count) {
			out_ittype = ISOTILE_NONE;
			out_origin = Cell(0, 0);
			out_link_index = -1;
			return(false);
		}
	}
}


void MapGeneratorClass::Smooth_Ice(void)
{
	int frst = IsometricTileTypeClass::Ice1Set;
	int last = IsometricTileTypeClass::Ice3Set + ICE_COUNT-1;
	Map.Reset_Iterator();
	CellClass * cptr = Map.Iterate();
	while (cptr != NULL) {
		int ittype = cptr->ITType;
		if (ittype >= frst && ittype <= last) {
			Cell cell = cptr->CellID;
			Map.Smoothen_Ice(cell, true);
		}
		cptr = Map.Iterate();
	}
}


void MapGeneratorClass::Generate_Lights(void)
{
	TagTypeClass * onoff = NULL;
	if (SeedData.UseTransitions) {
		onoff = TagTypeClass::From_Name("Light On/Off");
	}

	StructType glite = BuildingTypeClass::From_Name("GALITE");
	if (glite != STRUCT_NONE) {
		// Place lights in a circle around each start position, 8 cells away.
		HouseClass * hptr = House_From_HousesType(HouseTypeClass::From_Name("Special"));
		if (hptr != NULL) {
			bool old = Debug_Map;
			Debug_Map = true;
			int i;
			for (i = 0; i < SeedData.NumPlayers; i++) {
				Cell waypoint = Scen->Get_Waypoint_Cell(i);
				int tries = 20;

				static const int _light_counts[] = {0, 0, 2, 4};
				int light_count = _light_counts[SeedData.Time];
				if (SeedData.UseTransitions) {
					light_count = 4;
				}

				bool can_place = false;
				int j;
				while (tries >= 0 && !can_place) {
					double angle = Random_Fraction() * DEG_TO_RAD(360);
					can_place = true;

					for (j = 0; j < light_count; j++) {
						Cell place_cell = Move_Coord(Coord(waypoint), j * DEG_TO_RAD(360) / light_count + angle, 8 * CELL_LEPTON);
						if (!BuildingTypes[glite]->Legal_Placement(place_cell, hptr) || !Map.In_Radar(place_cell)) {
							can_place = false;
							break;
						}
					}

					if (can_place) {
						for (j = 0; j < light_count; j++) {
							Cell place_cell = Move_Coord(Coord(waypoint), j * DEG_TO_RAD(360) / light_count + angle, 8 * CELL_LEPTON);
							BuildingClass * light = new BuildingClass(BuildingTypes[glite], hptr);
							if (!light->Unlimbo(Coord(place_cell))) {
								delete light;
							} else {
								if (light != NULL && SeedData.UseTransitions) {
									light->Attach_Tag(Find_Or_Make(onoff));
								}
							}

						}
					}

					tries--;
				}
			}
			Debug_Map = old;
		}
	}
}


void MapGeneratorClass::Generate_Veinholes(void)
{
	int tries = 0;
	int placed = 0;
	int count = SeedData.VeinholeMonsters;

	int save_init = ScenarioInit;
	// Otherwise, Can_Monster_Go_Here always returns true, and the veinhole gets no ramps.
	ScenarioInit = 0;

	while (tries < 200 && placed < count) {

		Cell cell = MapRegionClass::Pick_Random_Clear_Map_Cell();

		Rect area(cell.X - 2, cell.Y - 2, 5, 5);

		if (Map.In_Local_Radar(Cell(area.X - 1, area.Y - 1))) {
			if (Map.In_Local_Radar(Cell(area.X + area.Width, area.Y - 1))) {
				if (Map.In_Local_Radar(Cell(area.X - 1, area.Y + area.Height))) {
					if (Map.In_Local_Radar(Cell(area.X + area.Width, area.Y + area.Height))) {
						bool valid = true;
						int height = Map[cell].Height;
						for (int y = area.Y; y < area.Y + area.Height; y++) {
							for (int x = area.X; x < area.X + area.Width; x++) {
								CellClass * cptr = &Map[Cell(x, y)];
								if (!MapRegionClass::CellData::Is_Not_Inviolate(cptr->CellID)) {
									valid = false;
								}
								if (!cptr->Is_Tile_Clear() || cptr->Height != height || cptr->Overlay != OVERLAY_NONE) {
									valid = false;
								}
							}
						}

						if (valid && VeinholeMonsterClass::Can_Monster_Go_Here(cell) && valid) {
							CellClass * cellptr = &Map[cell];
							for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
								CellClass * adjacent = &cellptr->Adjacent_Cell(dir);
								adjacent->Overlay = OVERLAY_VEINHOLE_DUMMY;
								adjacent->OverlayData = 0;
							}
							cellptr->Overlay = OVERLAY_VEINHOLE;
							cellptr->OverlayData = 0;

							new VeinholeMonsterClass(cellptr->CellID);
							for (int y = -2; y <= 2; y++) {
								for (int x = -2; x <= 2; x++) {
									CellClass * vein_cell = &Map[cell + Cell(x, y)];
									if (abs(y) == 2 || abs(x) == 2) {
										vein_cell->Place_Veins();
									}
									vein_cell->Recalc_Attributes();
								}
							}

							placed++;
						}
					}
				}
			}
		}

		tries++;
	}

	ScenarioInit = save_init;
}


DirtRoadLink::DirtRoadLink(Cell const & cell, FacingType dir) :
	Offset(cell),
	Facing(dir)
{

}


DirtRoadLink::DirtRoadLink(void) :
	Offset(0, 0),
	Facing(FACING_NONE)
{

}


DirtRoadLink::DirtRoadLink(DirtRoadLink const & that) :
	Offset(that.Offset),
	Facing(that.Facing)
{

}


DirtRoadNode::DirtRoadNode(IsometricTileType road_tile, Cell const & origin, IsometricTileType cap_tile, Cell const & cap_origin, int link_index) :
	Tile(road_tile),
	Origin(origin),
	CapTile(cap_tile),
	CapOrigin(cap_origin),
	BackLinkIndex(link_index)
{

}


DirtRoadNode::DirtRoadNode(void) :
	Tile(ISOTILE_NONE),
	Origin(Cell(0, 0)),
	CapTile(ISOTILE_NONE),
	CapOrigin(Cell(0, 0)),
	BackLinkIndex(-1)
{

}


DirtRoadNode::DirtRoadNode(DirtRoadNode const & that) :
	Tile(that.Tile),
	Origin(that.Origin),
	CapTile(that.CapTile),
	CapOrigin(that.CapOrigin),
	BackLinkIndex(that.BackLinkIndex)
{

}


DirtRoadTile::DirtRoadTile(DirtRoadLink const & link1) :
	ITType(ISOTILE_CLEAR)
{
	Count = 1;
	Links = new DirtRoadLink[1];
	Links[0] = link1;
}


DirtRoadTile::DirtRoadTile(DirtRoadLink const & link1, DirtRoadLink const & link2) :
	ITType(ISOTILE_CLEAR)
{
	Count = 2;
	Links = new DirtRoadLink[2];
	Links[0] = link1;
	Links[1] = link2;
}


DirtRoadTile::DirtRoadTile(DirtRoadLink const & link1, DirtRoadLink const & link2, DirtRoadLink const & link3) :
	ITType(ISOTILE_CLEAR)
{
	Count = 3;
	Links = new DirtRoadLink[3];
	Links[0] = link1;
	Links[1] = link2;
	Links[2] = link3;
}


DirtRoadTile::DirtRoadTile(DirtRoadLink const & link1, DirtRoadLink const & link2, DirtRoadLink const & link3, DirtRoadLink const & link4) :
	ITType(ISOTILE_CLEAR)
{
	Count = 4;
	Links = new DirtRoadLink[4];
	Links[0] = link1;
	Links[1] = link2;
	Links[2] = link3;
	Links[3] = link4;
}


DirtRoadTile::DirtRoadTile()// :
{
	Count = 0;
	Links = NULL;
}


DirtRoadTile::~DirtRoadTile(void)
{
	delete Links;
	Links = NULL;
}


// The index is the position in the tile set, starting with DirtRoadCurve. The last 8 are
// DirtRoadSlopes.
DirtRoadTile DirtRoadTiles[] = {
	/* 0 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(2, 0), FACING_NE)),
	/* 1 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(1, 0), FACING_E)),
	/* 2 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(1, 1), FACING_SE)),
	/* 3 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(1, 0), FACING_SW)),
	/* 4 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 5 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_N), DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 6 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_NE), DirtRoadLink(Cell(1, 1), FACING_E)),
	/* 7 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_NE), DirtRoadLink(Cell(1, 1), FACING_SE)),
	/* 8 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_NE), DirtRoadLink(Cell(0, 1), FACING_S)),
	/* 9 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_NE), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 10 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 11 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(0, 0), FACING_N)),
	/* 12 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(1, 2), FACING_SE)),
	/* 13 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(0, 1), FACING_S)),
	/* 14 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(1, 0), FACING_SW)),
	/* 15 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 16 */ DirtRoadTile(DirtRoadLink(Cell(2, 1), FACING_SE), DirtRoadLink(Cell(0, 1), FACING_S)),
	/* 17 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_SE), DirtRoadLink(Cell(1, 0), FACING_SW)),
	/* 18 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_SE), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 19 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_S), DirtRoadLink(Cell(1, 0), FACING_SW)),
	/* 20 */ DirtRoadTile(DirtRoadLink(Cell(0, 1), FACING_S), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 21 */ DirtRoadTile(DirtRoadLink(Cell(0, 1), FACING_S), DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 22 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_SW), DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 23 */ DirtRoadTile(DirtRoadLink(Cell(0, 1), FACING_W), DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 24 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(0, 1), FACING_S)),
	/* 25 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(0, 1), FACING_S), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 26 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 1), FACING_S), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 27 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 28 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(1, 0), FACING_E), DirtRoadLink(Cell(0, 1), FACING_S), DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 29 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(2, 2), FACING_SE), DirtRoadLink(Cell(1, 1), FACING_SW)),
	/* 30 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(1, 1), FACING_SW), DirtRoadLink(Cell(2, 2), FACING_SE)),
	/* 31 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(1, 1), FACING_SW)),
	/* 32 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(2, 2), FACING_SE)),
	/* 33 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(1, 1), FACING_SW), DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(2, 2), FACING_SE)),
	/* 34 */ DirtRoadTile(DirtRoadLink(Cell(3, 0), FACING_NE), DirtRoadLink(Cell(3, 2), FACING_E), DirtRoadLink(Cell(0, 2), FACING_W)),
	/* 35 */ DirtRoadTile(DirtRoadLink(Cell(3, 0), FACING_NE), DirtRoadLink(Cell(1, 2), FACING_SW)),
	/* 36 */ DirtRoadTile(DirtRoadLink(Cell(3, 0), FACING_NE), DirtRoadLink(Cell(1, 2), FACING_SW)),
	/* 37 */ DirtRoadTile(DirtRoadLink(Cell(3, 0), FACING_NE), DirtRoadLink(Cell(1, 2), FACING_SW)),
	/* 38 */ DirtRoadTile(DirtRoadLink(Cell(3, 0), FACING_NE), DirtRoadLink(Cell(1, 2), FACING_SW)),
	/* 39 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(1, 1), FACING_SW)),
	/* 40 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_NE), DirtRoadLink(Cell(1, 0), FACING_SW)),
	/* 41 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_NE), DirtRoadLink(Cell(1, 0), FACING_SW)),
	/* 42 */ DirtRoadTile(DirtRoadLink(Cell(1, 2), FACING_SW)),
	/* 43 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_SW)),
	/* 44 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_SW)),
	/* 45 */ DirtRoadTile(DirtRoadLink(Cell(3, 0), FACING_NE)),
	/* 46 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE)),
	/* 47 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE)),
	/* 48 */ DirtRoadTile(DirtRoadLink(Cell(4, 0), FACING_NE), DirtRoadLink(Cell(1, 1), FACING_SW)),
	/* 49 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_NE), DirtRoadLink(Cell(1, 3), FACING_SW)),
	/* 50 */ DirtRoadTile(),
	/* 51 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(3, 0), FACING_E)),
	/* 52 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(3, 0), FACING_E)),
	/* 53 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(3, 0), FACING_E)),
	/* 54 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(3, 0), FACING_E)),
	/* 55 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(2, 0), FACING_E)),
	/* 56 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(1, 0), FACING_E)),
	/* 57 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(0, 0), FACING_E)),
	/* 58 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(0, 0), FACING_E)),
	/* 59 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 60 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W)),
	/* 61 */ DirtRoadTile(DirtRoadLink(Cell(0, 1), FACING_W)),
	/* 62 */ DirtRoadTile(DirtRoadLink(Cell(2, 0), FACING_E)),
	/* 63 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_E)),
	/* 64 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_E)),
	/* 65 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(3, 1), FACING_E)),
	/* 66 */ DirtRoadTile(DirtRoadLink(Cell(0, 1), FACING_W), DirtRoadLink(Cell(3, 0), FACING_E)),
	/* 67 */ DirtRoadTile(),
	/* 68 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(3, 3), FACING_SE)),
	/* 69 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(3, 3), FACING_SE)),
	/* 70 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(3, 3), FACING_SE)),
	/* 71 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(3, 3), FACING_SE)),
	/* 72 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(2, 2), FACING_SE)),
	/* 73 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(1, 1), FACING_SE)),
	/* 74 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(1, 1), FACING_SE)),
	/* 75 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 76 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 77 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW)),
	/* 78 */ DirtRoadTile(DirtRoadLink(Cell(3, 3), FACING_SE)),
	/* 79 */ DirtRoadTile(DirtRoadLink(Cell(1, 2), FACING_SE)),
	/* 80 */ DirtRoadTile(DirtRoadLink(Cell(2, 2), FACING_SE)),
	/* 81 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(4, 2), FACING_SE)),
	/* 82 */ DirtRoadTile(DirtRoadLink(Cell(1, 1), FACING_NW), DirtRoadLink(Cell(2, 4), FACING_SE)),
	/* 83 */ DirtRoadTile(),
	/* 84 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 3), FACING_S)),
	/* 85 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 3), FACING_S)),
	/* 86 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 3), FACING_S)),
	/* 87 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 3), FACING_S)),
	/* 88 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 2), FACING_S)),
	/* 89 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 1), FACING_S)),
	/* 90 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 0), FACING_S)),
	/* 91 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 0), FACING_S)),
	/* 92 */ DirtRoadTile(DirtRoadLink(Cell(0, 3), FACING_S)),
	/* 93 */ DirtRoadTile(DirtRoadLink(Cell(0, 2), FACING_S)),
	/* 94 */ DirtRoadTile(DirtRoadLink(Cell(0, 2), FACING_S)),
	/* 95 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N)),
	/* 96 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N)),
	/* 97 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N)),
	/* 98 */ DirtRoadTile(DirtRoadLink(Cell(1, 0), FACING_N), DirtRoadLink(Cell(0, 3), FACING_S)),
	/* 99 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(1, 3), FACING_S)),
	/* 100 */ DirtRoadTile(),
	/* 101 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(0, 0), FACING_E)),
	/* 102 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(0, 0), FACING_E)),
	/* 103 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 0), FACING_S)),
	/* 104 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 0), FACING_S)),
	/* 105 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(0, 0), FACING_E)),
	/* 106 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_W), DirtRoadLink(Cell(0, 0), FACING_E)),
	/* 107 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 0), FACING_S)),
	/* 108 */ DirtRoadTile(DirtRoadLink(Cell(0, 0), FACING_N), DirtRoadLink(Cell(0, 0), FACING_S))
};


int Dirt_Road_Tile_Index(IsometricTileType ittype)
{
	if (ittype >= IsometricTileTypeClass::DirtRoadCurve && ittype < IsometricTileTypeClass::DirtRoadCurve + DIRT_ROAD_TILE_TOTAL) {
		return(ittype - IsometricTileTypeClass::DirtRoadCurve);
	}
	if (ittype < IsometricTileTypeClass::DirtRoadSlopes || ittype >= IsometricTileTypeClass::DirtRoadSlopes + DIRT_ROAD_SLOPES_COUNT) {
		return(0);
	}
	return(ittype - IsometricTileTypeClass::DirtRoadSlopes + DIRT_ROAD_TILE_TOTAL);
}


// Call this after the tiles of the theater were loaded.
void Init_Dirt_Roads(void)
{
	int i;
	for (i = 0; i < DIRT_ROAD_TILE_TOTAL; i++) {
		DirtRoadTiles[i].ITType = IsometricTileType(IsometricTileTypeClass::DirtRoadCurve + i);
	}
	for (i = 0; i < DIRT_ROAD_SLOPES_COUNT; i++) {
		DirtRoadTiles[i + DIRT_ROAD_TILE_TOTAL].ITType = IsometricTileType(IsometricTileTypeClass::DirtRoadSlopes + i);
	}
}
