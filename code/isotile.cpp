/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "isotile.h"

#include "_isotile.h"
#include "_map.h"
#include "anim.h"
#include "cell.h"
#include "globals.h"
#include "isotype.h"
#include "overtype.h"
#include "savestream.h"
#include "tracker.h"
#include "vector.h"


bool IsometricTileClass::Mark(MarkType mark)
{
	IsoTileSet * set = (IsoTileSet *)Get_Image_Data();
	if (set != NULL && BASECLASS::Mark(mark)) {

		for (int y = 0; y < Class->Height; y++) {
			for (int x = 0; x < Class->Width; x++) {
				Cell cell = PositionCell;
				cell += Cell(x, y);

				if (Map.In_Radar(cell)) {
					CellClass *cptr = &Map[cell];
					int subtile = Class->SubTile_Index(x, y);
					IsoTileRecord const * record = set->Fetch_Record_Pointer_Unsafe(subtile);
					if (record != NULL) {
						if (mark == MARK_UP) {
							if (cptr->ITType == Class->HeapID && cptr->SubTile == subtile) {
								cptr->ITType = TILE_NONE;
								cptr->SubTile = 0;
								cptr->Height -= record->Height;
							}
						} else if (mark == MARK_DOWN || mark == MARK_DOWN_FORCED) {
							if (Class->HeapID == TILE_CLEAR) {
								cptr->ITType = TILE_NONE;
								cptr->SubTile = 0;
							} else {
								cptr->ITType = Class->HeapID;
								cptr->SubTile = subtile;
								cptr->Ramp = Class->Ramp_Type(subtile);
								// Some cells of these slope tiles are plain ramps. Use the ramp
								// tile for them.
								if (cptr->ITType == IsometricTileTypeClass::SlopeSetPieces + 5) {
									switch (cptr->SubTile) {
										case 0:
										case 3:
										case 6:
										case 9:
											cptr->ITType = IsometricTileType(IsometricTileTypeClass::RampStart + 1);
											cptr->SubTile = 0;
											break;
										default:
											break;
									}
								}
								if (cptr->ITType == IsometricTileTypeClass::SlopeSetPieces2 + 5) {
									switch (cptr->SubTile) {
										case 0:
										case 3:
										case 6:
										case 9:
											cptr->ITType = IsometricTileType(IsometricTileTypeClass::MMRampBase + 1);
											cptr->SubTile = 0;
											break;
										default:
											break;
									}
								}
								if (cptr->ITType == IsometricTileTypeClass::SlopeSetPieces + 8 && cptr->SubTile <= 3) {
									cptr->ITType = IsometricTileTypeClass::RampStart;
									cptr->SubTile = 0;
								}
								if (cptr->ITType == IsometricTileTypeClass::SlopeSetPieces2 + 8 && cptr->SubTile <= 3) {
									cptr->ITType = IsometricTileTypeClass::MMRampBase;
									cptr->SubTile = 0;
								}
							}
							cptr->Smudge = SMUDGE_NONE;
							cptr->SmudgeData = 0;
							if (cptr->Overlay >= OVERLAY_LARGE_TIBERIUM01 && cptr->Overlay < OVERLAY_LARGE_TIBERIUM12) {
								cptr->IsAnimAttached = false;
								Coord ccoord = cptr->Center_Coord() + Coord(CELL_LEPTON_W + (CELL_LEPTON_W >> 1), CELL_LEPTON_H + (CELL_LEPTON_H >> 1), 0);
								for (int i = 0; i < Anims.Count(); i++) {
									AnimClass *anim = Anims[i];
									if (anim->Class == OverlayTypes[cptr->Overlay]->CellAnim) {
										if (anim->PositionCoord == ccoord) {
											delete anim;
											break;
										}
									}
								}
							}
							cptr->Overlay = OVERLAY_NONE;
							cptr->OverlayData = 0;
							cptr->Height += record->Height;
							cptr->Fixup_LAT();
							cptr->Adjacent_Cell(FACING_N).Fixup_LAT();
							cptr->Adjacent_Cell(FACING_E).Fixup_LAT();
							cptr->Adjacent_Cell(FACING_S).Fixup_LAT();
							cptr->Adjacent_Cell(FACING_W).Fixup_LAT();
						}
						cptr->Recalc_Attributes();
					}
				}
			}
		}

		if (mark == MARK_DOWN || mark == MARK_DOWN_FORCED) {
			// Otherwise the destructor removes the tile from the map again.
			IsDown = false;
			delete this;
		}
		return(true);
	}
	return(false);
}


/// <summary>
/// If you pass a cell, the tile is written to the map and this object is deleted. Don't use the
/// pointer afterward.
/// </summary>
IsometricTileClass::IsometricTileClass(IsometricTileType type, Cell const & cell) :
	BASECLASS(),
	Class(IsometricTileTypes[type])
{
	IsometricTiles.Add(this);

	if (cell != CELL_NONE) {
		Unlimbo(Coord(cell));
	}
}


IsometricTileClass::~IsometricTileClass(void)
{
	Detach_This_From_All(this, true);
	Limbo();
	Class = NULL;
	IsometricTiles.Delete(this);
	AbstractTypePtrTracker.Delete(this);
}


void IsometricTileClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Class);
}


/// <summary>
/// Always deletes this object, whether the tile was placed or not.
/// </summary>
bool IsometricTileClass::Unlimbo(Coord const & coord, Dir256 dir)
{
	IsInLimbo = false;
	PositionCoord = coord;
	if (!Mark(MARK_DOWN)) {
		delete this;
		return(false);
	}
	return(true);
}


bool IsometricTileClass::Limbo(void)
{
	if (!GameActive || IsInLimbo) {
		return(false);
	}
	Unselect();
	Detach_All(true);
	Mark(MARK_UP);
	IsInLimbo = true;
	IsToDisplay = false;
	return(true);
}


RTTIType IsometricTileClass::Fetch_RTTI(void) const
{
	return(RTTI_ISOTILE);
}


ClassID IsometricTileClass::Class_ID(void) const
{
	return(ClassID_IsometricTileClass);
}


ObjectTypeClass const * IsometricTileClass::Class_Of(void) const
{
	return(Class);
}


void IsometricTileClass::Draw_It(Point2D const & point, Rect const & cliprect) const
{
	//nothing
}
