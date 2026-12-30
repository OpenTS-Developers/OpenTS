/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "fog.h"

#include "_convert.h"
#include "_map.h"
#include "_rect.h"
#include "_surface.h"
#include "_tactica.h"
#include "anim.h"
#include "animtype.h"
#include "building.h"
#include "builtype.h"
#include "cell.h"
#include "convert.h"
#include "coord.h"
#include "crc.h"
#include "depthshape.h"
#include "draw.h"
#include "globals.h"
#include "goptions.h"
#include "house.h"
#include "inline.h"
#include "lightcon.h"
#include "objtype.h"
#include "rect.h"
#include "savestream.h"
#include "scheme.h"
#include "shapeset.h"
#include "smudtype.h"
#include "sun.h"
#include "tactical.h"
#include "terrain.h"
#include "vector.h"


DynamicVectorClass<FoggedObjectClass *> FoggedObjectClass::FoggyObjects;
IndexClass<int, FoggedObjectClass *> FoggedObjectClass::FoggedObjectIndex;


FoggedObjectClass::FoggedObjectClass(void) :
	BASECLASS(),
	Overlay(OVERLAY_NONE),
	House(NULL),
	OverlayData(0),
	RTTI(RTTI_NONE),
	Position(0,0,0),
	BoundingRect(0,0,0,0),
	CellHeight(0),
	Smudge(SMUDGE_NONE),
	SmudgeData(0),
	Records(),
	CanDraw(true)
{
	FoggyObjects.Add(this);
}


FoggedObjectClass::FoggedObjectClass(Coord const & coord, OverlayType type, int data) :
	BASECLASS(),
	Overlay(type),
	House(NULL),
	OverlayData(data),
	RTTI(RTTI_OVERLAY),
	Position(coord),
	CellHeight(Map[coord].Height),
	Smudge(SMUDGE_NONE),
	SmudgeData(0),
	Records(),
	CanDraw(true)
{
	CellClass * cellptr = &Map[coord];
	BoundingRect = Union(cellptr->Overlay_Render_Rect(), cellptr->Overlay_Shadow_Render_Rect());
	BoundingRect.X += TacticalMap->TacPixelX;
	BoundingRect.Y += TacticalMap->TacPixelY;
	BoundingRect -= TacticalRect.Top_Left();

	FoggyObjects.Add(this);

	Cell cell = Get_Cell();
	// Unique for each cell and type, because Cell::As_Int is a multiple of 64.
	int id = cell.As_Int() - RTTI + INT_MAX;
	FoggedObjectIndex.Add_Index(id, this);
}


FoggedObjectClass::FoggedObjectClass(Coord const & coord, SmudgeType type, int data) :
	BASECLASS(),
	Overlay(OVERLAY_NONE),
	House(NULL),
	OverlayData(0),
	RTTI(RTTI_SMUDGE),
//	Position(coord),
	CellHeight(Map[coord].Height),
	Smudge(type),
	SmudgeData(data),
	Records(),
	CanDraw(true)
{
	Coord crd;
	Point2D point;
	CellClass * cellptr = &Map[coord];
	crd = Coord(coord);
	crd.Z = LEVEL_LEPTON_H * cellptr->Height;
	Position = crd;

	TacticalMap->Coord_To_Pixel(crd, point);
	point += Point2D(ISO_TILE_PIXEL_W / -2, ISO_TILE_PIXEL_H / -2);
	BoundingRect = Rect(point.X, point.Y, ISO_TILE_PIXEL_W, ISO_TILE_PIXEL_H);
	BoundingRect.X += TacticalMap->TacPixelX;
	BoundingRect.Y += TacticalMap->TacPixelY;

	FoggyObjects.Add(this);

	Cell cell = Get_Cell();
	int id = cell.As_Int() - RTTI + INT_MAX;
	FoggedObjectIndex.Add_Index(id, this);
}


FoggedObjectClass::FoggedObjectClass(BuildingClass * object, bool fade) :
	BASECLASS(),
	Overlay(OVERLAY_NONE),
	House(object->House),
	OverlayData(0),
	RTTI(RTTI_BUILDING),
	Position(object->PositionCoord),
	CellHeight(Map[(Coord const &)object->PositionCoord].Height),
	Smudge(SMUDGE_NONE),
	SmudgeData(0),
	Records(),
	CanDraw(fade)
{
	BoundingRect = object->Get_Render_Rect();

	FoggyObjects.Add(this);

	Cell cell = Get_Cell();
	int id = cell.As_Int() - RTTI + INT_MAX;
	FoggedObjectIndex.Add_Index(id, this);

	object->IsFogged = true;
	int shapenum = object->Shape_Number();

	DrawRecord record(object->Class, shapenum, 0, 0);
	if (object->Class->IsLaserFence && (object->LaserFenceFrame == 12 || object->LaserFenceFrame == 8)) {
		record.HeightAdjust = 1;
	} else {
		record.HeightAdjust = 0;
		if (object->Class->IsFirestormWall) {
			record.HeightAdjust = 1;
		}
	}
	Records.Add(record);

	for (int i = 0; i < BANIM_COUNT; i++) {
		if (object->Anims[i] != NULL) {
			object->Anims[i]->Draw.IsFogged = true;
			AnimTypeClass *atype = object->Anims[i]->Class;
			BoundingRect = Union(BoundingRect, object->Anims[i]->Get_Visual_Rect());
			Records.Add(DrawRecord(atype, atype->Start + object->Anims[i]->Fetch_Stage(), 0, object->Anims[i]->Draw.ZAdjust));
		}
	}

	TacticalMap->Register_Dirty_Area(BoundingRect);
	BoundingRect.X += TacticalMap->TacPixelX;
	BoundingRect.Y += TacticalMap->TacPixelY;
}


FoggedObjectClass::FoggedObjectClass(TerrainClass * object) :
	BASECLASS(),
	Overlay(OVERLAY_NONE),
	House(NULL),
	OverlayData(0),
	RTTI(RTTI_TERRAIN),
	Position(object->PositionCoord),
	CellHeight(Map[(Coord const &)object->PositionCoord].Height),
	Smudge(SMUDGE_NONE),
	SmudgeData(0),
	Records(),
	CanDraw(true)
{
	BoundingRect = object->Get_Render_Rect();
	BoundingRect.X += TacticalMap->TacPixelX;
	BoundingRect.Y += TacticalMap->TacPixelY;

	FoggyObjects.Add(this);

	Records.Add(DrawRecord(object->Class, 0, 0, 0));

	Cell cell = Get_Cell();
	int id = cell.As_Int() - RTTI + INT_MAX;
	FoggedObjectIndex.Add_Index(id, this);
}


FoggedObjectClass::~FoggedObjectClass(void)
{
	FoggyObjects.Delete(this);

	Cell cell = Get_Cell();
	int id = cell.As_Int() - RTTI + INT_MAX;
	FoggedObjectIndex.Remove_Index(id);

	if (RTTI == RTTI_BUILDING) {
		BuildingClass *bptr = Map[cell].Cell_Building();
		if (bptr != NULL) {
			bptr->IsFogged = false;
			for (int i = 0; i < BANIM_COUNT; i++) {
				if (bptr->Anims[i] != NULL) {
					bptr->Anims[i]->Draw.IsFogged = false;
				}
			}
		}
	}

	if (TacticalMap != NULL) {
		Rect rect = BoundingRect;
		rect -= Point2D(TacticalMap->TacPixelX, TacticalMap->TacPixelY);
		TacticalMap->Register_Dirty_Area(rect);
	}
}


void Draw_Fogged_Objects(Rect const & rect)
{
	if (MainWindow == NULL) {
		return;
	}

	Rect cliprect = Intersect(rect, TacticalRect);
	if (!cliprect.Is_Valid()) {
		return;
	}

	for (int index = 0; index < FoggedObjectClass::FoggedObjectIndex.Count(); index++) {

		FoggedObjectClass * data = FoggedObjectClass::FoggedObjectIndex.Fetch_By_Position(index);

		if (!data->CanDraw) {
			continue;
		}

		Rect rectangle = data->BoundingRect;
		rectangle.X -= TacticalMap->TacPixelX;
		rectangle.Y = rectangle.Y - TacticalMap->TacPixelY + TacticalRect.Y;
		rectangle.X += TacticalRect.X;

		Rect clipped = Intersect(cliprect, rectangle);
		if (!clipped.Is_Valid()) {
			continue;
		}

		switch (data->RTTI) {

			case RTTI_OVERLAY: {
				CellClass * cellptr = &Map[(Coord)data->Position];

				// Put the old overlay into the cell until it is drawn.
				OverlayType saveoverlay = cellptr->Overlay;
				int saveoverlaydata = cellptr->OverlayData;
				cellptr->Overlay = data->Overlay;
				cellptr->OverlayData = data->OverlayData;

				Coord coord = Coord_Whole(Coord(cellptr->CellID));
				Point2D point;
				TacticalMap->Coord_To_Pixel(coord, point);
				point.X += ISO_TILE_PIXEL_W / -2;

				cellptr->Draw_Overlay(point, cliprect);
				cellptr->Draw_Overlay_Shadow(point, cliprect);

				cellptr->Overlay = saveoverlay;
				cellptr->OverlayData = saveoverlaydata;
				break;
			}

			case RTTI_TERRAIN: {
				Coord * position = &data->Position;
				ObjectTypeClass * type = data->Records[0].TypeClass;
				CellClass * cellptr = &Map[(Coord)*position];
				int shapenum = data->Records[0].FrameNumber;
				ShapeSet const * shape = (ShapeSet const *)type->Get_Image_Data();

				Point2D xy;
				TacticalMap->Coord_To_Pixel((Coord)*position, xy);
				xy += Point2D(TacticalRect.X - cliprect.X, TacticalRect.Y - cliprect.Y);

				int zadjust = -TacticalMap->Z_Lepton_To_Pixel(((Coord)*position).Z);

				if (cellptr->Drawer == NULL) {
					cellptr->Init_Drawer(NULL, 0x10000, 0, NORMAL_LIGHT, NORMAL_LIGHT, NORMAL_LIGHT);
				}

				Draw_Shape(*LogicalSurface, *cellptr->Drawer, shape, shapenum, xy, cliprect, ShapeFlags_Type(SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZWRITE), NULL, zadjust - 4, ZGRAD_90DEG, cellptr->TileBrightness);

				if (DrawShapeShadows) {
					Draw_Shape(*LogicalSurface, *cellptr->Drawer, shape, shapenum + shape->Get_Count() / 2, xy, cliprect, ShapeFlags_Type(SHAPE_DARKEN|SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ZWRITE), NULL, zadjust - 2, ZGRAD_GROUND, NORMAL_LIGHT);
				}
				break;
			}

			case RTTI_BUILDING: {
				for (int record = 0; record < data->Records.Count(); record++) {

					BuildingTypeClass * type = (BuildingTypeClass *)data->Records[record].TypeClass;
					int shapenum = data->Records[record].FrameNumber;
					ShapeSet const * shape = (ShapeSet const *)type->Get_Image_Data();
					unsigned char heightadjust = data->Records[record].HeightAdjust;
					LightConvertClass * converter = ColorSchemes[data->House->Scheme]->Converter;

					if (record == 0) {

						Coord * position = &data->Position;
						Point2D drawpoint;
						TacticalMap->Coord_To_Pixel(*position - Coord(CELL_LEPTON_W / 2, CELL_LEPTON_H / 2, 0), drawpoint);
						CellClass * cellptr = &Map[(Coord)*position];
						drawpoint += Point2D(TacticalRect.X - cliprect.X, TacticalRect.Y - cliprect.Y);

						if (type->IsInvisibleInGame) {
							break;
						}

						int zadjust = type->NormalZAdjust;

						Point2D shapepoint = drawpoint;
						int height = drawpoint.Y + (shape != NULL ? shape->Get_Height() / 2 : 0);
						Rect shapeclip = cliprect;
						if (shapeclip.Height > height) {
							shapeclip.Height = height;
						}

						Point2D zdrawpoint = BUILDING_DEPTH_NORTH_CORNER;
						zdrawpoint += type->ZShapePointMove;
						Point2D zsizeoffset(type->Width() * CELL_LEPTON - CELL_LEPTON, type->Height() * CELL_LEPTON - CELL_LEPTON);
						zdrawpoint -= TacticalMap->Coord_To_Pixel_Absolute(zsizeoffset);

						int zlepton = -TacticalMap->Z_Lepton_To_Pixel(((Coord)*position).Z);
						int brightness = Map[(Coord)*position].Brightness + type->ExtraLight;

						if (cellptr->Drawer == NULL) {
							cellptr->Init_Drawer(NULL, 0x10000, 0, NORMAL_LIGHT, NORMAL_LIGHT, NORMAL_LIGHT);
						}
						ConvertClass * drawconvert = type->IsTerrainPalette ? cellptr->Drawer : converter;

						if (shape != NULL && shapeclip.Height > 0) {
							if (heightadjust) {
								Draw_Shape(*LogicalSurface, *drawconvert, shape, shapenum, shapepoint, shapeclip, ShapeFlags_Type(SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZWRITE), NULL, zlepton - 2, ZGRAD_GROUND, brightness);
								Draw_Shape(*LogicalSurface, *drawconvert, shape, shapenum + shape->Get_Count() / 2, shapepoint, shapeclip, ShapeFlags_Type(SHAPE_DARKEN|SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZWRITE), NULL, zlepton - 2, ZGRAD_GROUND, NORMAL_LIGHT);
							} else {
								Draw_Shape(*LogicalSurface, *drawconvert, shape, shapenum, shapepoint, shapeclip, ShapeFlags_Type(SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZWRITE), NULL, zlepton + zadjust - 2, ZGRAD_90DEG, brightness, &BuildingDepthShape, zdrawpoint);
								Draw_Shape(*LogicalSurface, *drawconvert, shape, shapenum + shape->Get_Count() / 2, shapepoint, shapeclip, ShapeFlags_Type(SHAPE_DARKEN|SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZWRITE), NULL, zlepton - 2, ZGRAD_GROUND, NORMAL_LIGHT);
							}
						}

						if (type->BibShape != NULL) {
							Draw_Shape(*LogicalSurface, *drawconvert, type->BibShape, shapenum, drawpoint, cliprect, ShapeFlags_Type(SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZWRITE), NULL, zlepton - 3, ZGRAD_GROUND, brightness);
						}

					} else {

						AnimTypeClass * anim = (AnimTypeClass *)type;

						if (anim->DetailLevel > Options.DetailLevel || shape == NULL) {
							continue;
						}

						Coord * position = &data->Position;
						Point2D drawpoint;
						TacticalMap->Coord_To_Pixel(*position - Coord(CELL_LEPTON_W / 2, CELL_LEPTON_H / 2, 0), drawpoint);
						drawpoint += Point2D(TacticalRect.X - cliprect.X, TacticalRect.Y - cliprect.Y);

						int brightness = NORMAL_LIGHT;
						if (!anim->IsUseNormalLight) {
							brightness = Map[(Coord)*position].Brightness;
						}

						ConvertClass * animconvert;
						if (converter != NULL && anim->IsShouldUseCellDrawer) {
							animconvert = (ConvertClass *)converter;
						} else {
							animconvert = AnimDrawer;
						}

						int zadjust = data->Records[record].ZAdjust;

						if (anim->IsFlat) {
							Draw_Shape(*LogicalSurface, *animconvert, shape, shapenum, drawpoint, cliprect, ShapeFlags_Type(SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZGRAD), NULL, zadjust - TacticalMap->Z_Lepton_To_Pixel(((Coord)*position).Z) - 2, ZGRAD_GROUND, brightness);
						} else {
							Draw_Shape(*LogicalSurface, *animconvert, shape, shapenum, drawpoint, cliprect, ShapeFlags_Type(SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA|SHAPE_ZGRAD), NULL, zadjust - TacticalMap->Z_Lepton_To_Pixel(((Coord)*position).Z) - 2, ZGRAD_90DEG, brightness);
						}
					}
				}
				break;
			}

			case RTTI_SMUDGE: {
				Point2D point;
				point.X = data->BoundingRect.X - TacticalMap->TacPixelX + TacticalRect.X + ISO_TILE_PIXEL_W / 2 - cliprect.X;
				point.Y = data->BoundingRect.Y - TacticalMap->TacPixelY + TacticalRect.Y - cliprect.Y;

				ShapeSet const * shape = (ShapeSet const *)SmudgeTypes[data->Smudge]->Get_Image_Data();
				if (shape != NULL) {
					Coord * position = &data->Position;
					CellClass * cellptr = &Map[(Coord)*position];
					Draw_Shape(*LogicalSurface, *cellptr->Drawer, shape, data->SmudgeData, point, cliprect, ShapeFlags_Type(SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_ALPHA), NULL, -TacticalMap->Z_Lepton_To_Pixel(((Coord)*position).Z), ZGRAD_90DEG, cellptr->TileBrightness);
				}
				break;
			}

			default:
				break;
		}
	}
}


void Update_Fogged_Objects(void)
{
	for (int i = 0; i < FoggedObjectClass::FoggyObjects.Count(); i++) {
		FoggedObjectClass *fptr = FoggedObjectClass::FoggyObjects[i];
		if (fptr->Get_Head_Record_Occupy_List() != NULL) {
			const Cell * list = fptr->Get_Head_Record_Occupy_List();
			Cell cell = fptr->Get_Cell();
			while (*list != REFRESH_EOL) {
				Cell ncell = *list + cell;
				Map[ncell].IsFogged = true;
				list++;
			}
		} else {
			Map[(Coord)fptr->Position].IsFogged = true;
		}
	}
}


void FoggedObjectClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Overlay);
	stream.Serialize(House);
	stream.Serialize(OverlayData);
	stream.Serialize(RTTI);
	stream.Serialize(Position);
	stream.Serialize(BoundingRect);
	stream.Serialize(CellHeight);
	stream.Serialize(Smudge);
	stream.Serialize(SmudgeData);
	stream.Serialize(Records);
	stream.Serialize(CanDraw);
}


void FoggedObjectClass::Post_Load(void)
{
	BASECLASS::Post_Load();

		Cell cell = Get_Cell();
		int id = cell.As_Int() - RTTI + INT_MAX;
		FoggedObjectIndex.Add_Index(id, this);
}


Cell const * FoggedObjectClass::Get_Head_Record_Occupy_List(void)
{
	if (RTTI == RTTI_BUILDING) {
		return(Records[0].TypeClass->Occupy_List());
	}
	return(NULL);
}


RTTIType FoggedObjectClass::Fetch_RTTI(void) const
{
	return(RTTI_FOGGEDOBJECT);
}


ClassID FoggedObjectClass::Class_ID(void) const
{
	return(ClassID_FoggedObjectClass);
}


void FoggedObjectClass::Compute_CRC(CRCEngine &crc) const
{
	BASECLASS::Compute_CRC(crc);
}


ObjectTypeClass * FoggedObjectClass::Get_Head_Record_Object_Type(void)
{
	if (Records.Count() > 0) {
		return(Records[0].TypeClass);
	}
	return(NULL);
}


Cell FoggedObjectClass::Get_Cell(void)
{
	return(Position.As_Cell());
}
