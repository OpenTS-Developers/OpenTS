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

#include "tactical.h"

#include "_alpha.h"
#include "_convert.h"
#include "_font.h"
#include "_map.h"
#include "_rect.h"
#include "_rtti.h"
#include "_rules.h"
#include "_surface.h"
#include "_tactica.h"
#include "_zbuffer.h"
#include "alphashp.h"
#include "anim.h"
#include "animtype.h"
#include "building.h"
#include "builtype.h"
#include "cell.h"
#include "convert.h"
#include "coord.h"
#include "data.h"
#include "detmath.h"
#include "dialog.h"
#include "display.h"
#include "draw.h"
#include "dsurface.h"
#include "fog.h"
#include "font.h"
#include "globals.h"
#include "house.h"
#include "houstype.h"
#include "incdec.h"
#include "inline.h"
#include "ionblast.h"
#include "isotype.h"
#include "laser.h"
#include "layer.h"
#include "mixfile.h"
#include "mouse.h"
#include "overtype.h"
#include "ovrlight.h"
#include "rules.h"
#include "savestream.h"
#include "scheme.h"
#include "session.h"
#include "stimer.h"
#include "sun.h"
#include "terrain.h"
#include "terrtype.h"
#include "vector.h"
#include "vein.h"
#include "waypoint.h"
#include "zbuffer.h"

#include "ramp.hh"
#include "scrspeed.hh"
#include "side.h"

#include <utility>
#include <vector>


extern Point2D Lerp(Point2D const & a, Point2D const & b, float t);

#ifdef _DEBUG
bool DrawOccupierLinks = false;
bool OccupationBitPrint = false;
bool PassabilityPrint = false;
#endif


Rect TacticalDimensions(0,0,0,0);	// the rectangle the tactical view occupies, set by Set_View_Dimensions
std::vector<Tactical::Selectable> Tactical::SelectableObjects;


DynamicVectorClass<DirtyAreaStruct> Tactical::DirtyAreas;

DynamicVectorClass<ShadowControlClass *> Tactical::ShadowControls;


Tactical::Tactical(void) :
	LastAIFrame(-1),
	TacPixelX(0),
	TacPixelY(0),
	LastTacPixelX(0),
	LastTacPixelY(0),
	ZoomFactor(1.0),
	MoveFrom(COORD_NONE),
	MoveTo(COORD_NONE),
	MoveSpeed(0),
	MoveFactor(0),
	TacticalCoord(0,0),
	LastTacticalCoord(0,0),
	DesiredTacticalCoord(0,0),
	IsFirstRender(true),
	IsToRedraw(false),
	VisibleCellRect(RECT_NONE),
	RubberBandStart(0,0),
	RubberBandEnd(0,0),
	WaypointAnimCounter(0),
	WaypointAnimTimer()
{
	ScreenText[0] = '\0';

	CoordToPixelMatrix.Make_Identity();
	CoordToPixelMatrix.Rotate_X(RAD_60);
	CoordToPixelMatrix.Rotate_Z(RAD_45);
	CoordToPixelMatrix.Scale(ISO_TILE_PIXEL_W / CELL_LEPTON_DIAG);

	float x_scale = (float)(CELL_LEPTON_W / CELL_PIXEL_W) + 0.6667f;
	float y_scale = (float)(CELL_LEPTON_H / CELL_PIXEL_H) + 0.3333302f;
	PixelToCoordMatrix.Set(
		 y_scale, x_scale, 0.0f, 0.0f,
		-y_scale, x_scale, 0.0f, 0.0f,
		 0.0f,    0.0f,    1.0f, 0.0f);

	TacticalMap = this;
}


Tactical::~Tactical(void)
{
	TacticalMap = NULL;
}



Point2D Tactical::Rectangular_To_Isometric(Point2D point)
{
	Point2D iso;
	iso.X = point.X * ISO_TILE_PIXEL_W / 2;
	iso.Y = point.X * ISO_TILE_PIXEL_H / 2;
	iso.X += point.Y * ISO_TILE_PIXEL_W / -2;
	iso.Y += point.Y * ISO_TILE_PIXEL_H / 2;
	return(iso);
}


Point2D Tactical::Coord_To_Pixel_Absolute(Coord const & coord)
{
	Point2D pixel = Rectangular_To_Isometric(Point2D(coord.X, coord.Y));
	pixel.X /= CELL_LEPTON;
	pixel.Y /= CELL_LEPTON;
	pixel.Y -= Z_Lepton_To_Pixel(coord.Z);
	return(pixel);
}


Point2D Tactical::Coord_To_Pixel_Absolute(Point2D const & point)
{
	Point2D pixel = Rectangular_To_Isometric(point);
	pixel /= CELL_LEPTON;
	int lift = Z_Lepton_To_Pixel(0);
	return(pixel);
}


Point2D Tactical::Pixel_To_Lepton(Point2D const & pixel)
{
	Vector3 vector(pixel.X, pixel.Y, 0.0);
	vector = PixelToCoordMatrix * vector;
	return(Point2D(vector.X, vector.Y));
}


int Tactical::Z_Lepton_To_Pixel(LEPTON lepton)
{
	int fudge = 0;

	static double pixels_per_lepton = ISO_TILE_PIXEL_W / CELL_LEPTON_DIAG;
	static double z_pixels_per_lepton = DetMath::sin(RAD_60) * pixels_per_lepton;

	// From height level 9 on, the result would be one pixel too low without this.
	if (lepton >= (CELL_LEPTON * 3) + (CELL_LEPTON / 2) + 40) {
		fudge = 1;
	}

	return(int(lepton * z_pixels_per_lepton + fudge + 0.5));
}


LEPTON Tactical::Pixel_To_Z_Lepton(int pixel)
{
	static double z_leptons_per_pixel = CELL_LEPTON_DIAG / (DetMath::sin(RAD_60) * ISO_TILE_PIXEL_W);

	return(LEPTON(z_leptons_per_pixel * (pixel - 0.5)));
}


/***********************************************************************************************
 * DisplayClass::Coord_To_Pixel -- Determines X and Y pixel coordinates.                       *
 *                                                                                             *
 *    This is the routine that figures out the location on the screen for                      *
 *    a specified coordinate. It is one of the fundamental routines                            *
 *    necessary for rendering the game objects. It performs some quick                         *
 *    tests to see if the coordinate is in a visible region and returns                        *
 *    this check as a boolean value.                                                           *
 *                                                                                             *
 * INPUT:   coord -- The coordinate to check.                                                  *
 *                                                                                             *
 *          x,y   -- Reference to the pixel coordinates that this                              *
 *                   coordinate would be when rendered.                                        *
 *                                                                                             *
 * OUTPUT:  bool; Is this coordinate in a visible portion of the map?                          *
 *                                                                                             *
 * WARNINGS:   If the coordinate is not in a visible portion of the                            *
 *             map, then this X and Y parameters are not set.                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/14/1994 JLB : Created.                                                                 *
 *   12/15/1994 JLB : Converted to member function.                                            *
 *   01/07/1995 JLB : Uses inline functions to extract coord components.                       *
 *   08/09/1995 JLB : Uses new coordinate system.                                              *
 *=============================================================================================*/
#define	EDGE_ZONE_W (ISO_TILE_PIXEL_W*6)
#define	EDGE_ZONE_H	(ISO_TILE_PIXEL_H*6)
// The pixel is relative to the tactical view and is set even if this returns false.
bool Tactical::Coord_To_Pixel(Coord const & coord, Point2D & pixel)
{
	pixel = Coord_To_Pixel_Absolute(coord);
	pixel -= Point2D(TacPixelX, TacPixelY);

	if (pixel.X < -EDGE_ZONE_W) {
		return(false);
	}

	if (pixel.X > TacticalDimensions.Width + EDGE_ZONE_W) {
		return(false);
	}

	if (pixel.Y < -EDGE_ZONE_H) {
		return(false);
	}

	if (pixel.Y > TacticalDimensions.Height + EDGE_ZONE_H) {
		return(false);
	}

	return(true);
}


/***********************************************************************************************
 * DisplayClass::Pixel_To_Coord -- converts screen coord to COORDINATE                         *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      x,y      pixel coordinates to convert                                                  *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      COORDINATE of pixel                                                                    *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/09/1994 BR : Created.                                                                  *
 *   12/06/1994 JLB : Uses map dimension variables in display class.                           *
 *   12/10/1994 JLB : Uses union to speed building coordinate value.                           *
 *=============================================================================================*/
Coord Tactical::Pixel_To_Coord(Point2D const & pixel)
{
	/*
	**	If pixel coordinate is over the tactical map, then translate it into a coordinate
	**	value. If not, then just return with NULL.
	*/
	if (pixel.X < TacticalDimensions.Width && pixel.Y < TacticalDimensions.Height + TacticalDimensions.Y) {

		/*
		**	Normalize the pixel coordinates to be relative to the upper left corner
		**	of the tactical map. The coordinates are expressed in leptons.
		*/
		Point2D lepton = Pixel_To_Lepton(pixel + Point2D(TacPixelX, TacPixelY));
		return(Coord(lepton.X, lepton.Y, 0));
	}

	return(COORD_NONE);
}


/// <summary>
/// Converts a distance in pixels, such as the position of an animation on its building, to leptons.
/// </summary>
Coord Tactical::Pixel_To_Coord_Absolute(Point2D const & pixel)
{
	/*
	**	If pixel coordinate is over the tactical map, then translate it into a coordinate
	**	value. If not, then just return with NULL.
	*/
	if (pixel.X < TacticalDimensions.Width && pixel.Y < TacticalDimensions.Height) {

		Point2D lepton = Pixel_To_Lepton(pixel);
		return(Coord(lepton.X, lepton.Y, 0));
	}

	return(COORD_NONE);
}


/// <summary>
/// With a negative speed, the view is there at once. A speed that doesn't exist does nothing.
/// </summary>
void Tactical::Setup_Trigger_Scroll(Coord const & coord, int speed)
{
	static float _speeds[SCROLL_SPEED_COUNT] = {
		0.0015f,
		0.0030f,
		0.0075f,
		0.0300f,
		0.0600f
	};

	if (speed >= SCROLL_SPEED_COUNT) return;

	Map.Break_Follow_Mode();

	Point2D to;
	Coord_To_Pixel(coord, to);
	to.X += TacPixelX;
	to.Y += TacPixelY;

	MoveFactor = 0;
	if (speed < 0) {
		MoveSpeed = 0;
		Set_Tactical_Position(to);
		return;
	}

	MoveSpeed = _speeds[speed];
	MoveTo = to;
	MoveFrom = TacticalCoord;
}


void Tactical::AI(void)
{
	bool coordchanged = false;

	if (LastAIFrame != Frame) {
		if (ScenarioActive) {
			if (MoveTo != COORD_NONE && MoveSpeed != 0) {
				MoveFactor += MoveSpeed;
				if (MoveFactor > 1.0) {
					MoveFactor = 1.0;
				}

				Point2D move = Lerp(MoveFrom, MoveTo, MoveFactor);

				if (MoveFactor >= 1.0) {
					MoveTo = Point2D(0,0);
					MoveFrom = Point2D(0,0);
					MoveSpeed = 0;
					MoveFactor = 0;
				}

				Set_Tactical_Position(move);
				coordchanged = true;
			}
		}

		if (WaypointAnimTimer == 0) {
			WaypointAnimTimer = Rule->WaypointAnimationSpeed;
			WaypointAnimCounter++;
		}
	}

	LastAIFrame = Frame;

	if (DesiredTacticalCoord != TacticalCoord && !coordchanged) {
		Set_Tactical_Position(DesiredTacticalCoord);
	}
}


/// <summary>
/// Draws the ground and the buildings in this area again in the next Render. The area is relative
/// to the tactical view.
/// </summary>
void Tactical::Register_Dirty_Area(Rect area, bool refresh_shroud)
{
	int best_index = -1;
	int best = 0x7FFFFFFF;

	for (int i = 0; i < DirtyAreas.Count(); i++) {

		Rect rect = DirtyAreas[i].Area;
		Rect inter = Intersect(rect, area);
		Rect whole = Union(rect, area);

		if (inter.Is_Valid()) {
			if (inter == area) {
				if (!refresh_shroud || DirtyAreas[i].IsToRefreshShroud) {
					return;
				}
			} else if (inter == rect) {
				if (refresh_shroud || !DirtyAreas[i].IsToRefreshShroud) {
					DirtyAreas.Delete_Index(i);
					i--;
				}
			} else {
				int size = whole.Size();
				if (size < (rect.Size() + area.Size()) && size < best) {
					best = size;
					best_index = i;
				}
			}
		}

	}

	if (best_index == -1) {
		DirtyAreas.Add(DirtyAreaStruct(area, refresh_shroud));
	} else {
		DirtyAreas[best_index] = DirtyAreaStruct(Union(area, DirtyAreas[best_index].Area), refresh_shroud || DirtyAreas[best_index].IsToRefreshShroud);
	}
}


void Tactical_noop(int,int,int,int)
{

}


void Tactical::Wipe_Depth(bool fullredraw, int xoff, int yoff, Rect const & cliprect)
{
	if (!fullredraw && DirtyAreas.Count()) {
		for (int i = DirtyAreas.Count() - 1; i >= 0; i--) {
			// The areas were registered before the view was scrolled.
			Rect redraw = DirtyAreas[i].Area;
			redraw += Point2D(xoff, yoff);
			redraw = Intersect(TacticalRect - TacticalRect.TopLeft, redraw);
			DirtyAreas[i].Area = redraw;

			if (!redraw.Is_Valid()) {
				DirtyAreas.Delete_Index(i);
			} else {
				DepthBuffer->Update(redraw);
			}
		}
	}

	if (!CellRedraw.empty() && !fullredraw) {
		for (int i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = CellRedraw[i]->Cell_Coord();
			coord.Z = 0;
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);
			pixel += Point2D(ISO_TILE_PIXEL_W, ISO_TILE_PIXEL_H) / -2;
			pixel += TacticalRect.TopLeft;

			if (MainWindow) {
				CellRedraw[i]->Wipe_Depth(pixel, cliprect);
			}
		}
	}
}


void Tactical::Render_Tiles(Rect const & xpanrect, Rect const & ypanrect, bool fullredraw)
{
	if (fullredraw) {
		Draw_Tiles(TacticalRect, TacticalRect);
	} else {
		if (xpanrect.Is_Valid()) {
			Draw_Tiles(xpanrect, xpanrect);
		}
		if (ypanrect.Is_Valid()) {
			Draw_Tiles(ypanrect, ypanrect);
		}
	}

	if (!CellRedraw.empty() && !fullredraw) {
		for (int i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = Coord_Whole(Coord(CellRedraw[i]->Fetch_CellID()));
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);

			Rect rect;
			rect.X = pixel.X - ISO_TILE_PIXEL_W / 2;
			rect.Y = pixel.Y;
			rect.Width = ISO_TILE_PIXEL_W;
			rect.Height = ISO_TILE_PIXEL_H;
			rect.Y += TacticalRect.Y;

			Rect inter = Intersect(TacticalRect, rect);

			if (inter.Is_Valid()) {
				Draw_Tiles(CellRedraw[i]->Fetch_CellID(), rect);
			}
		}
	}

	if (DirtyAreas.Count() && !fullredraw) {
		for (int j = DirtyAreas.Count() - 1; j >= 0; j--) {
			Rect redraw = DirtyAreas[j].Area;
			redraw.Y += TacticalRect.Y;
			redraw = Intersect(TacticalRect, redraw);

			if (redraw.Is_Valid()) {
				Draw_Tiles(redraw, redraw);
			}
		}
	}
}


void Tactical::Render_Tile_Shadows(Rect const & xpanrect, Rect const & ypanrect, bool fullredraw)
{
	if (fullredraw) {
		Draw_Tile_Shadows(TacticalRect, TacticalRect);
	} else {
		if (xpanrect.Is_Valid()) {
			Draw_Tile_Shadows(xpanrect, xpanrect);
		}
		if (ypanrect.Is_Valid()) {
			Draw_Tile_Shadows(ypanrect, ypanrect);
		}
	}

	if (!CellRedraw.empty() && !fullredraw) {
		for (int i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = Coord_Whole(Coord(CellRedraw[i]->Fetch_CellID()));
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);

			Rect rect;
			rect.X = pixel.X - ISO_TILE_PIXEL_W / 2;
			rect.Y = pixel.Y;
			rect.Width = ISO_TILE_PIXEL_W;
			rect.Height = ISO_TILE_PIXEL_H;
			rect.Y += TacticalRect.Y;

			Rect inter = Intersect(TacticalRect, rect);

			if (inter.Is_Valid()) {
				Draw_Tile_Shadows(inter, inter);
			}
		}
	}

	if (DirtyAreas.Count()) {
		for (int j = DirtyAreas.Count() - 1; j >= 0; j--) {
			Rect redraw = DirtyAreas[j].Area;
			redraw.Y += TacticalRect.Y;
			redraw = Intersect(TacticalRect, redraw);

			if (redraw.Is_Valid()) {
				Draw_Tile_Shadows(redraw, redraw);
			}
		}
	}
}


void Tactical::Render_Overlays(Rect const & xpanrect, Rect const & ypanrect, bool fullredraw)
{
	if (fullredraw) {
		Draw_Overlays(TacticalRect);
	} else {
		if (xpanrect.Is_Valid()) {
			Draw_Overlays(xpanrect);
		}
		if (ypanrect.Is_Valid()) {
			Draw_Overlays(ypanrect);
		}
	}

	if (!CellRedraw.empty() && !fullredraw) {
		for (int i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = Coord_Whole(Coord(CellRedraw[i]->Fetch_CellID()));
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);

			Rect rect;
			rect.X = pixel.X - ISO_TILE_PIXEL_W / 2;
			rect.Y = pixel.Y;
			rect.Width = ISO_TILE_PIXEL_W;
			rect.Height = ISO_TILE_PIXEL_H;
			rect.Y += TacticalRect.Y;

			Draw_Overlays(rect);
		}
	}

	if (DirtyAreas.Count()) {
		for (int i = DirtyAreas.Count() - 1; i >= 0; i--) {
			Rect redraw = DirtyAreas[i].Area;
			redraw.Y += TacticalRect.Y;
			redraw = Intersect(TacticalRect, redraw);

			if (redraw.Is_Valid()) {
				Draw_Overlays(redraw);
			}
		}
	}
}


void Tactical::Render_Fogged_Objects(Rect const & xpanrect, Rect const & ypanrect, bool fullredraw)
{
	if (fullredraw) {
		Draw_Fogged_Objects(TacticalRect);
	} else {
		if (xpanrect.Is_Valid()) {
			Draw_Fogged_Objects(xpanrect);
		}
		if (ypanrect.Is_Valid()) {
			Draw_Fogged_Objects(ypanrect);
		}
	}

	if (!CellRedraw.empty() && !fullredraw) {
		for (int i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = Coord_Whole(Coord(CellRedraw[i]->Fetch_CellID()));
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);

			Rect rect;
			rect.X = pixel.X - ISO_TILE_PIXEL_W / 2;
			rect.Y = pixel.Y + TacticalRect.Y;
			rect.Width = ISO_TILE_PIXEL_W;
			rect.Height = ISO_TILE_PIXEL_H;

			Draw_Fogged_Objects(rect);
		}
	}

	if (DirtyAreas.Count()) {
		for (int i = DirtyAreas.Count() - 1; i >= 0; i--) {
			Rect redraw = DirtyAreas[i].Area;
			redraw.Y += TacticalRect.Y;
			redraw = Intersect(TacticalRect, redraw);

			if (redraw.Is_Valid()) {
				Draw_Fogged_Objects(redraw);
			}
		}
	}
}


void Tactical::Render_Shroud(Rect const & xpanrect, Rect const & ypanrect, Rect const & cliprect, bool fullredraw)
{
	if (!CellRedraw.empty() && !fullredraw) {
		for (int i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = CellRedraw[i]->Cell_Coord();
			coord.Z = 0;
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);
			pixel += Point2D(ISO_TILE_PIXEL_W, ISO_TILE_PIXEL_H) / -2;
			pixel += TacticalRect.TopLeft;

			if (MainWindow) {
				CellRedraw[i]->Draw_Shroud_And_Fog(pixel, cliprect);
			}
			AlphaShapeClass::Draw_In_Area(pixel, cliprect);
		}
	} else if (fullredraw) {
		Draw_Shroud(TacticalRect);
	}

	if (xpanrect.Is_Valid() && !fullredraw) {
		Draw_Shroud(xpanrect);
	}
	if (ypanrect.Is_Valid() && !fullredraw) {
		Draw_Shroud(ypanrect);
	}

	for (int i = 0; i < DirtyAreas.Count(); i++) {
		Rect redraw = DirtyAreas[i].Area + TacticalRect.TopLeft;
		Rect inter = Intersect(redraw, cliprect);

		if (DirtyAreas[i].IsToRefreshShroud) {
			AlphaBuffer->Update(inter);
			Draw_Shroud(inter);
		}
	}
}


void Tactical::Render_Buildings(Rect const & xpanrect, Rect const & ypanrect, bool fullredraw)
{
	int i;

	if (!CellRedraw.empty()) {
		for (i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = Coord_Whole(Coord(CellRedraw[i]->Fetch_CellID()));
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);

			Rect rect;
			rect.X = pixel.X - ISO_TILE_PIXEL_W / 2;
			rect.Y = pixel.Y;
			rect.Width = ISO_TILE_PIXEL_W;
			rect.Height = ISO_TILE_PIXEL_H;

			Rect cliprect = rect;

			rect.Y += TacticalRect.Y;
			cliprect.Y += TacticalRect.Y;

			Draw_Buildings(true, rect, cliprect);
		}
	}

	if (DirtyAreas.Count()) {
		for (i = DirtyAreas.Count() - 1; i >= 0; i--) {
			Rect redraw = DirtyAreas[i].Area;
			redraw.Y += TacticalRect.Y;
			Rect inter = Intersect(TacticalRect, redraw);
			if (inter.Is_Valid()) {
				Rect cliprect = inter;
				Draw_Buildings(true, inter, cliprect);
			}
		}
	}

	if (fullredraw) {
		Draw_Buildings(true, TacticalRect, TacticalRect);
	} else {
		if (xpanrect.Is_Valid()) {
			Draw_Buildings(true, xpanrect, xpanrect);
		}
		if (ypanrect.Is_Valid()) {
			Draw_Buildings(true, ypanrect, ypanrect);
		}
	}
}


void Tactical::Render_Terrain(Rect const & xpanrect, Rect const & ypanrect, bool fullredraw)
{
	int i;

	if (!CellRedraw.empty()) {
		for (i = 0; i < (int)CellRedraw.size(); i++) {
			Coord coord = Coord_Whole(Coord(CellRedraw[i]->Fetch_CellID()));
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);

			Rect rect;
			rect.X = pixel.X - ISO_TILE_PIXEL_W / 2;
			rect.Y = pixel.Y;
			rect.Width = ISO_TILE_PIXEL_W;
			rect.Height = ISO_TILE_PIXEL_H;

			Rect cliprect = rect;

			rect.Y += TacticalRect.Y;
			cliprect.Y += TacticalRect.Y;

			Draw_Terrain(true, rect, cliprect);
		}
	}

	if (DirtyAreas.Count()) {
		for (i = DirtyAreas.Count() - 1; i >= 0; i--) {
			Rect redraw = DirtyAreas[i].Area;
			redraw.Y += TacticalRect.Y;
			Rect inter = Intersect(TacticalRect, redraw);

			if (inter.Is_Valid()) {
				Rect cliprect = inter;
				Draw_Terrain(true, inter, cliprect);
			}
		}
	}

	if (fullredraw) {
		Draw_Terrain(true, TacticalRect, TacticalRect);
	} else {
		if (xpanrect.Is_Valid()) {
			Draw_Terrain(true, xpanrect, xpanrect);
		}
		if (ypanrect.Is_Valid()) {
			Draw_Terrain(true, ypanrect, ypanrect);
		}
	}
}


void Tactical::Render_Outside_Map(Surface & surface)
{
	Point2D minimum;
	Point2D maximum;
	Tactical_Position_Limits(minimum, maximum);

	int left = minimum.X - TacticalRect.Width / 2 - TacPixelX;
	int right = maximum.X + TacticalRect.Width / 2 - TacPixelX;
	int top = TacticalRect.Y + minimum.Y - TacticalRect.Height / 2 - TacPixelY;
	int bottom = TacticalRect.Y + maximum.Y + TacticalRect.Height / 2 - TacPixelY;

	if (left > TacticalRect.X) {
		surface.Fill_Rect(Rect(TacticalRect.X, TacticalRect.Y, left - TacticalRect.X, TacticalRect.Height), TBLACK);
	}

	if (right < TacticalRect.X + TacticalRect.Width) {
		surface.Fill_Rect(Rect(right, TacticalRect.Y, TacticalRect.X + TacticalRect.Width - right, TacticalRect.Height), TBLACK);
	}

	if (top > TacticalRect.Y) {
		surface.Fill_Rect(Rect(TacticalRect.X, TacticalRect.Y, TacticalRect.Width, top - TacticalRect.Y), TBLACK);
	}

	if (bottom < TacticalRect.Y + TacticalRect.Height) {
		surface.Fill_Rect(Rect(TacticalRect.X, bottom, TacticalRect.Width, TacticalRect.Y + TacticalRect.Height - bottom), TBLACK);
	}
}


/// <summary>
/// Call this with DRAW_PASS_PAN, DRAW_PASS_BACKGROUND and DRAW_PASS_FOREGROUND in this order, or
/// once with DRAW_PASS_FULL. If the view was scrolled, CompositeSurface and TileSurface are
/// swapped.
/// </summary>
void Tactical::Render(Surface & surface, bool fullredraw, int drawpass)
{
	static bool scrolled_off_screen = false;

	Surface * composite = &surface;

	SelectableObjects.clear();
	bool has_selectable_buildings = Contains_Selectable_Buildings(TacticalRect);

	int xoffset = LastTacPixelX - TacPixelX;
	int yoffset = LastTacPixelY - TacPixelY;

	// If the view moved by more than its size, nothing of the old picture can be used.
	if (drawpass == DRAW_PASS_PAN) {
		if (abs(xoffset) < TacticalRect.Width && abs(yoffset) < TacticalRect.Height) {
			scrolled_off_screen = false;
		} else {
			fullredraw = true;
			scrolled_off_screen = true;
		}
	} else {
		if (scrolled_off_screen) {
			fullredraw = true;
		}
	}

	if (fullredraw) {
		xoffset = 0;
		yoffset = 0;
	}

	// Check if the ground has to be drawn.
	bool render;
	if (fullredraw) {
		render = true;
	} else if (IsFirstRender) {
		if (has_selectable_buildings) {
			render = true;
		} else {
			render = IsToRedraw || DirtyAreas.Count() != 0 || TacPixelX != LastTacPixelX || TacPixelY != LastTacPixelY;
		}
	} else if (has_selectable_buildings) {
		render = true;
	} else if (DirtyAreas.Count() == 0 && IsToRedraw) {
		render = true;
	} else if (DirtyAreas.Count() == 0 && TacticalCoord.X == LastTacticalCoord.X && TacticalCoord.Y == LastTacticalCoord.Y) {
		render = false;
	} else {
		render = IsToRedraw || DirtyAreas.Count() != 0 || TacPixelX != LastTacPixelX || TacPixelY != LastTacPixelY;
	}

	if (drawpass != DRAW_PASS_FOREGROUND && render) {

		// Move the old picture, and the depth and alpha buffers with it.
		unsigned panwidth = abs(xoffset);
		unsigned panheight = abs(yoffset);
		int ystart = (yoffset >= 0) ? 0 : -yoffset;
		int xstart = (xoffset >= 0) ? 0 : -xoffset;

		Rect sourcerect(TacticalDimensions.X + xstart, TacticalDimensions.Y + ystart,
					TacticalDimensions.Width - panwidth, TacticalDimensions.Height - panheight);
		Rect destrect(TacticalDimensions.X + ((xoffset <= 0) ? 0 : xoffset),
					TacticalDimensions.Y + ((yoffset <= 0) ? 0 : yoffset),
					TacticalDimensions.Width - panwidth, TacticalDimensions.Height - panheight);

		if (xoffset != 0 || yoffset != 0) {
			if (drawpass == DRAW_PASS_PAN || drawpass == DRAW_PASS_FULL) {
				CompositeSurface->Blit_From(destrect, *TileSurface, sourcerect);
			}
			if (drawpass == DRAW_PASS_PAN || drawpass == DRAW_PASS_FULL) {
				DepthBuffer->Pan(-xoffset, -yoffset, 0xFFFFu);
			}
			if (drawpass == DRAW_PASS_PAN || drawpass == DRAW_PASS_FULL) {
				AlphaBuffer->Pan(-xoffset, -yoffset, 0x7Fu);
			}
			if (drawpass == DRAW_PASS_PAN || drawpass == DRAW_PASS_FULL) {

				Surface * oldcomp = CompositeSurface;
				CompositeSurface = TileSurface;
				TileSurface = oldcomp;
				composite = CompositeSurface;
				LogicalSurface = CompositeSurface;
			}
		} else {
			if (fullredraw && (drawpass == DRAW_PASS_PAN || drawpass == DRAW_PASS_FULL)) {
				DepthBuffer->Fill(0xFFFFu);
				AlphaBuffer->Fill(127u);
			}
		}

		if (drawpass == DRAW_PASS_PAN) {
			return;
		}

		if (!Debug_Map) {
			Register_Dirty_Buildings(Rect(TacticalRect.X - 64, TacticalRect.Y - 64, TacticalRect.Width + 128, TacticalRect.Height + 128));
		}

		Surface * prevlogical = LogicalSurface;
		LogicalSurface = TileSurface;
		LogicalSurface->Lock();

		if (drawpass == DRAW_PASS_BACKGROUND || drawpass == DRAW_PASS_FULL) {

			// Find the strips that came into view.
			bool scrolled_left = LastTacPixelX > TacPixelX;
			bool scrolled_right = LastTacPixelX < TacPixelX;
			bool scrolled_up = LastTacPixelY > TacPixelY;
			bool scrolled_down = LastTacPixelY < TacPixelY;

			Rect leftstrip(TacticalRect.X, TacticalRect.Y, panwidth, TacticalRect.Height);
			Rect rightstrip(TacticalRect.X + TacticalRect.Width - panwidth, TacticalRect.Y, panwidth, TacticalRect.Height);
			Rect leftclip = Intersect(leftstrip, TacticalRect);
			Rect rightclip = Intersect(rightstrip, TacticalRect);

			Rect topstrip;
			Rect bottomstrip;
			if (scrolled_left || scrolled_right) {
				int stripx = scrolled_left ? TacticalRect.X + panwidth : TacticalRect.X;
				topstrip = Rect(stripx, TacticalRect.Y, TacticalRect.Width - panwidth, panheight);
				bottomstrip = Rect(stripx, TacticalRect.Y + TacticalRect.Height - panheight, TacticalRect.Width - panwidth, panheight);
			} else {
				topstrip = Rect(TacticalRect.X, TacticalRect.Y, TacticalRect.Width, panheight);
				bottomstrip = Rect(TacticalRect.X, TacticalRect.Y + TacticalRect.Height - panheight, TacticalRect.Width, panheight);
			}
			Rect topclip = Intersect(topstrip, TacticalRect);
			Rect bottomclip = Intersect(bottomstrip, TacticalRect);

			Rect bounds(TacticalRect.X + (scrolled_left ? panwidth : 0),
					TacticalRect.Y + (scrolled_up ? panheight : 0),
					TacticalRect.Width - panwidth, TacticalRect.Height - panheight);

			Rect xpanrect(0, 0, 0, 0);
			Rect ypanrect(0, 0, 0, 0);
			if (scrolled_left) {
				xpanrect = leftclip;
			} else if (scrolled_right) {
				xpanrect = rightclip;
			}
			if (scrolled_up) {
				ypanrect = topclip;
			} else if (scrolled_down) {
				ypanrect = bottomclip;
			}

			// Draw the ground with the buildings, and all terrain objects that aren't animated.
			Wipe_Depth(fullredraw, xoffset, yoffset, bounds);
			Render_Shroud(xpanrect, ypanrect, bounds, fullredraw);
			Render_Tiles(xpanrect, ypanrect, fullredraw);
			Render_Fogged_Objects(xpanrect, ypanrect, fullredraw);
			Render_Overlays(xpanrect, ypanrect, fullredraw);
			Render_Terrain(xpanrect, ypanrect, fullredraw);
			Render_Tile_Shadows(xpanrect, ypanrect, fullredraw);
			Render_Buildings(xpanrect, ypanrect, fullredraw);

			for (int index = DirtyAreas.Count() - 1; index >= 0; index--) {
				DirtyAreas.Delete_Index(index);
			}

			LogicalSurface->Unlock();
			LogicalSurface = prevlogical;
			CellRedraw.clear();
		}
	}

	LastTacticalCoord.X = TacticalCoord.X;
	LastTacticalCoord.Y = TacticalCoord.Y;
	LastTacPixelX = TacPixelX;
	LastTacPixelY = TacPixelY;

	if (drawpass == DRAW_PASS_BACKGROUND || drawpass == DRAW_PASS_FULL) {
		LogicalSurface->Blit_From(TacticalRect, *TileSurface, TacticalRect);
	}

	if (drawpass == DRAW_PASS_FOREGROUND || drawpass == DRAW_PASS_FULL) {
		int i;

		// Draw everything that can change in every frame. With true, waypoints, rally points and
		// the placement cursor are only drawn where there is shroud.
		Add_Buildings_To_Selectable(TacticalRect);
		composite->Lock();
		Surface * savedlogical = LogicalSurface;
		LogicalSurface = composite;
		Draw_Waypoints(false);
		Draw_Rally_Points(false);
		Draw_Placement(false);

#ifdef _DEBUG
		if (DrawOccupierLinks) Debug_Draw_Occupier_Links();
		if (OccupationBitPrint) Debug_Draw_Occupation_Flags();
#endif

		VeinholeMonsterClass::Draw_All();
		IonBlastClass::Draw_All();
		Draw_Objects(true);
		SpotLightClass::Draw_All();
		LaserDrawClass::Draw_All();

		for (i = 0; i < CurrentObject.Count(); i++) {
			ObjectClass * object = CurrentObject[i];
			if (object->Class_Of() != NULL && object->Class_Of()->IsHasRadialIndicator) {
				object->Draw_Radial_Indicator();
			}
		}

		Draw_Rubber_Band();
		Draw_Waypoints(true);
		Draw_Rally_Points(true);
		Draw_Placement(true);

		for (i = 0; i < CurrentObject.Count(); i++) {
			ObjectClass * object = CurrentObject[i];
			if (object->Is_Techno() && ((TechnoClass*)object)->IsSelected) {
				if (TechnoClass::ActionLines == true && ((TechnoClass*)object)->House->Is_Player_Commanded()) {
					((TechnoClass*)object)->Draw_Action_Line();
				}
			}
		}

		Render_Outside_Map(*composite);

		LogicalSurface = savedlogical;
		composite->Unlock();
		Draw_Screen_Text(ScreenText);

		IsFirstRender = false;
		IsToRedraw = false;
	}
}


void Tactical::Set_Caption_Text(int text_id)
{
	if (text_id == -1) {
		Clear_Caption_Text();
	} else {
		strcpy(ScreenText, Fetch_String(text_id));
	}
}


void Tactical::Clear_Caption_Text(void)
{
	ScreenText[0] = '\0';
}


void Tactical::Draw_Screen_Text(char const * text)
{
	if (Debug_Map) {
		return;
	}
	if (text == NULL || !strlen(text)) {
		return;
	}
	if (CompositeSurface->Is_GDI_Backed()) {
		DSurface * surface = (DSurface *)CompositeSurface;
		Rect rect = TacticalRect;
		HDC hdc = surface->GetDC();
		if (hdc != NULL) {
			HFONT font = CreateFont(48, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_RASTER_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, FF_SWISS | DEFAULT_PITCH, NULL);
			HGDIOBJ h = SelectObject(hdc, font);
			Point2D point = Point2D(TacticalRect.Width / 2, TacticalRect.Height / 2);
			SetBkMode(hdc, TRANSPARENT);
			SetTextAlign(hdc, TA_CENTER);
			SetTextColor(hdc, RGB(0, 0, 0));
			TextOut(hdc, rect.X + point.X + 3, rect.Y + point.Y + 3, text, strlen(text));

			RGBClass text_color = SCREEN_TEXT_DEFAULT_COLOR;
			if (PlayerPtr != nullptr && PlayerPtr->Class->Side != SIDE_NONE) {
				text_color = Sides[PlayerPtr->Class->Side]->ScreenTextColor;
			}

			SetTextColor(hdc, RGB(text_color.Get_Red(), text_color.Get_Green(), text_color.Get_Blue()));
			TextOut(hdc, rect.X + point.X, rect.Y + point.Y, text, strlen(text));

			SelectObject(hdc, h);
			DeleteObject(font);
			surface->ReleaseDC(hdc);
		}
	}
}


void Tactical::Draw_Placement(bool drawtrans)
{
	Cell start = Cell(0, 0);

	if (Map.PendingObject == NULL) {
		return;
	}

	Point2D mouse = MouseCursor->Get_Mouse_Point();
	if (!TacticalRect.Is_Point_Within(mouse)) {
		return;
	}

	Cell dims;
	if (Map.PendingObject->Fetch_RTTI() == RTTI_BUILDINGTYPE && ((BuildingTypeClass *)Map.PendingObject)->IsGate) {
		dims = Cell(3, 3);
		start = Cell(-1, -1);
	} else {
		dims = Map.Get_Occupy_Dimensions(Map.CursorSize);
	}

	bool all_valid = true;
	for (int cx = start.X; cx < dims.X; cx++) {
		for (int cy = start.Y; cy < dims.Y; cy++) {
			Cell cell = Cell(cx, cy) + Map.ZoneCell + Map.ZoneOffset;
			Coord coord = Coord_Whole(Coord(cell));
			Point2D pixel;
			Coord_To_Pixel(coord, pixel);
			pixel.X = ISO_TILE_PIXEL_W / -2 + pixel.X;
			if (Map.In_Radar(cell)) {
				CellClass * cellptr = &Map[cell];
				all_valid = cellptr->Draw_Placement_Cursor(pixel, TacticalRect, drawtrans) && all_valid;
			}
		}
	}

	RTTIType rtti = Map.PendingObject->Fetch_RTTI();

	if (Debug_Map && Map.PendingObjectPtr != NULL) {
		Coord coord = Coord(start + Map.ZoneCell + Map.ZoneOffset, 0);
		if (rtti == RTTI_BUILDINGTYPE) {
			coord = Coord_Whole(coord);
		}
		coord.Z = Map.Get_Height_GL(coord);
		Map.PendingObjectPtr->Set_Coord(coord);
		Point2D pixel;
		Coord_To_Pixel(coord, pixel);
		if (rtti != RTTI_ISOTILETYPE) {
			Map.PendingObjectPtr->Editor_Draw_It(pixel, TacticalRect);
		}
	}

	if (all_valid && Map.PendingObjectPtr != NULL && Map.PendingObjectPtr->Fetch_RTTI() == RTTI_BUILDING) {
		BuildingClass * bptr = (BuildingClass *)Map.PendingObjectPtr;
		if (bptr->Class->IsLaserFencePost) {
			Draw_Fence_Placement(drawtrans, Cell(start.X, start.Y) + Map.ZoneCell + Map.ZoneOffset);
		} else if (bptr->Class->IsFirestormWall) {
			Draw_Firestorm_Wall_Placement(drawtrans, Cell(start.X, start.Y) + Map.ZoneCell + Map.ZoneOffset);
		} else if (bptr->Class->ToOverlay != NULL && bptr->Class->ToOverlay->IsWall) {
			Draw_Wall_Placement(drawtrans, Cell(start.X, start.Y) + Map.ZoneCell + Map.ZoneOffset);
		}
	}
}


void Tactical::Draw_Fence_Placement(bool drawtrans, Cell cell)
{
	for (int index = 0; index < FACING_COUNT; index += FACING_COUNT / 4) {
		Cell scan = cell;
		int count = 0;
		int range = ((BuildingClass *)Map.PendingObjectPtr)->Class->ThreatRange >> 8;
		if (range <= 0) {
			continue;
		}

		FacingType facing = (FacingType)index;
		BuildingClass * building = NULL;
		bool found = false;
		while (true) {
			scan = Adjacent_Cell(scan, facing);
			building = Map[scan].Cell_Building();
			if (building != NULL) {
				found = true;
				break;
			}
			CellClass * cellptr = &Map[scan];
			if (cellptr->Cell_Terrain(false) != NULL) {
				break;
			}
			if (cellptr->Ramp > 0) {
				break;
			}
			if (cellptr->Passability != 0) {
				break;
			}
			if (++count >= range) {
				break;
			}
		}

		if (found && building->Class->IsLaserFencePost && building->House->Is_Player_Control() && count > 0) {
			int flags = drawtrans ? (SHAPE_ZERO_ALPHA | SHAPE_WIN_REL | SHAPE_CENTER | SHAPE_TRANSLUCENT75)
								  : (SHAPE_NONZERO_ALPHA | SHAPE_WIN_REL | SHAPE_CENTER | SHAPE_TRANSLUCENT75);
			Cell drawcell = Adjacent_Cell(cell, facing);
			for (int i = count; i > 0; i--) {
				int yoff = -1 - LEVEL_PIXEL_H_1 * Map[drawcell].Height;
				int zoff = -2 - LEVEL_PIXEL_H_1 * Map[drawcell].Height;
				Coord coord = Coord_Whole(Coord(drawcell));
				Point2D pixel;
				Coord_To_Pixel(coord, pixel);
				Point2D point;
				point.X = ISO_TILE_PIXEL_W / -2 + pixel.X + ISO_TILE_PIXEL_W / 2;
				point.Y = pixel.Y + yoff;
				Draw_Shape(*LogicalSurface, *NormalDrawer, (ShapeSet const *)DisplayClass::PlacementShapes, 0, point, TacticalRect, (ShapeFlags_Type)flags, 0, zoff);
				drawcell = Adjacent_Cell(drawcell, facing);
			}
		}
	}
}


void Tactical::Draw_Firestorm_Wall_Placement(bool drawtrans, Cell cell)
{
	for (int index = 0; index < FACING_COUNT; index += FACING_COUNT / 4) {
		Cell scan = cell;
		int count = 0;
		BuildingTypeClass * cls = ((BuildingClass *)Map.PendingObjectPtr)->Class;
		int range = cls->ThreatRange >> 8;
		if (range <= 0) {
			continue;
		}

		FacingType facing = (FacingType)index;
		bool found = false;
		while (true) {
			scan = Adjacent_Cell(scan, facing);
			BuildingClass * building = Map[scan].Cell_Building();
			if (building != NULL && building->Class->IsFirestormWall && building->House->Is_Player_Control()) {
				found = true;
				break;
			}
			if (Map[scan].Is_Clear_To_Build(cls->Speed, cls, PlayerPtr)) {
				if (++count < range) {
					continue;
				}
			}
			break;
		}

		if (found && count > 0) {
			int flags = drawtrans ? (SHAPE_ZERO_ALPHA | SHAPE_WIN_REL | SHAPE_CENTER | SHAPE_TRANSLUCENT75)
								  : (SHAPE_NONZERO_ALPHA | SHAPE_WIN_REL | SHAPE_CENTER | SHAPE_TRANSLUCENT75);
			Cell drawcell = Adjacent_Cell(cell, facing);
			for (int i = count; i > 0; i--) {
				int yoff = -1 - LEVEL_PIXEL_H_1 * Map[drawcell].Height;
				int zoff = -2 - LEVEL_PIXEL_H_1 * Map[drawcell].Height;
				Coord coord = Coord_Whole(Coord(drawcell));
				Point2D pixel;
				Coord_To_Pixel(coord, pixel);
				Point2D point;
				point.X = ISO_TILE_PIXEL_W / -2 + pixel.X + ISO_TILE_PIXEL_W / 2;
				point.Y = pixel.Y + yoff;
				Draw_Shape(*LogicalSurface, *NormalDrawer, (ShapeSet const *)DisplayClass::PlacementShapes, 0, point, TacticalRect, (ShapeFlags_Type)flags, 0, zoff);
				drawcell = Adjacent_Cell(drawcell, facing);
			}
		}
	}
}

void Tactical::Draw_Wall_Placement(bool drawtrans, Cell cell)
{
	OverlayTypeClass const * to_overlay = ((BuildingClass *)Map.PendingObjectPtr)->Class->ToOverlay;
	if (to_overlay == NULL) {
		return;
	}

	for (int index = 0; index < FACING_COUNT; index += FACING_COUNT / 4) {
		Cell scan = cell;
		int count = 0;
		BuildingTypeClass * cls = ((BuildingClass *)Map.PendingObjectPtr)->Class;
		int range = cls->ThreatRange >> 8;
		if (range <= 0) {
			continue;
		}

		FacingType facing = (FacingType)index;
		bool found = false;
		while (true) {
			scan = Adjacent_Cell(scan, facing);
			CellClass * cellptr = &Map[scan];
			if (cellptr->Overlay != OVERLAY_NONE && to_overlay->HeapID == cellptr->Overlay && PlayerPtr->HeapID == Map[scan].Owner) {
				found = true;
				break;
			}
			if (Map[scan].Is_Clear_To_Build(cls->Speed, cls, PlayerPtr)) {
				if (++count < range) {
					continue;
				}
			}
			break;
		}

		if (found && count > 0) {
			int flags = drawtrans ? (SHAPE_ZERO_ALPHA | SHAPE_WIN_REL | SHAPE_CENTER | SHAPE_TRANSLUCENT75)
								  : (SHAPE_NONZERO_ALPHA | SHAPE_WIN_REL | SHAPE_CENTER | SHAPE_TRANSLUCENT75);
			Cell drawcell = Adjacent_Cell(cell, facing);
			for (int i = count; i > 0; i--) {
				int yoff = -1 - LEVEL_PIXEL_H_1 * Map[drawcell].Height;
				int zoff = -2 - LEVEL_PIXEL_H_1 * Map[drawcell].Height;
				Coord coord = Coord_Whole(Coord(drawcell));
				Point2D pixel;
				Coord_To_Pixel(coord, pixel);
				Point2D point;
				point.X = ISO_TILE_PIXEL_W / -2 + pixel.X + ISO_TILE_PIXEL_W / 2;
				point.Y = pixel.Y + yoff;
				Draw_Shape(*LogicalSurface, *NormalDrawer, (ShapeSet const *)DisplayClass::PlacementShapes, 0, point, TacticalRect, (ShapeFlags_Type)flags, 0, zoff);
				drawcell = Adjacent_Cell(drawcell, facing);
			}
		}
	}
}


bool Tactical::Blit_Tiles(void)
{
	return(LogicalSurface->Blit_From(TacticalRect, *TileSurface, TacticalRect));
}


void Tactical::Set_View_Dimensions(Rect const & dimensions)
{
	TacticalDimensions = dimensions;

	/*
	**	Adjust the tactical cell if it is now in an invalid position
	**	because of the changed dimensions.
	*/
	Set_Tactical_Position(DesiredTacticalCoord);
}


void Tactical::Set_Tactical_Position(Point2D const & point)
{
	Point2D clamped = Clamp_Pixel_To_Tactical(point);
	TacticalCoord = clamped;
	DesiredTacticalCoord = clamped;
	Update_Visible_Cells();
	IsToRedraw = true;
}


void Tactical::Set_Tactical_Position(Coord const & coord)
{
	Point2D pixel = Coord_To_Pixel_Absolute(coord);

	pixel -= Point2D(TacPixelX, TacPixelY);
	pixel += Point2D(TacPixelX, TacPixelY);

	Set_Tactical_Position(pixel);
}


Point2D Tactical::Get_Tactical_Position(void)
{
	return(TacticalCoord);
}


Point2D Tactical::Get_Relative_Tactical_Position(void)
{
	Point2D tac_offset = Point2D(TacPixelX, TacPixelY);
	return(TacticalCoord - tac_offset);
}


void Tactical::Rectangular_To_Isometric(int xin, int yin, int & xout, int & yout)
{
	xout = xin * ISO_TILE_PIXEL_W / 2;
	yout = xin * ISO_TILE_PIXEL_H / 2;
	xout += yin * ISO_TILE_PIXEL_W / -2;
	yout += yin * ISO_TILE_PIXEL_H / 2;
}


void Tactical::Isometric_To_Rectangular(int xin, int yin, int & xout, int & yout)
{
	xout = ((ISO_TILE_PIXEL_W / 2) * yin + (ISO_TILE_PIXEL_H / 2) * xin) / 576 - 65536;
	yout = ((ISO_TILE_PIXEL_W / 2) * yin - (ISO_TILE_PIXEL_H / 2) * xin) / 576 + 65536;
}


void Tactical::Cell_To_Rectangular(int xin, int yin, int & xout, int & yout)
{
	int xsh = xin << 8;
	int ysh = yin << 8;
	int y = ((ISO_TILE_PIXEL_W / 2) * ysh - (ISO_TILE_PIXEL_H / 2) * xsh) / 576 + 65536;
	int x = ((ISO_TILE_PIXEL_W / 2) * ysh + (ISO_TILE_PIXEL_H / 2) * xsh) / 576 - 65536;
	xout = x;
	yout = y;
}


void Tactical::Lepton_To_Map_Pixel(int xin, int yin, int & xout, int & yout)
{
	Rectangular_To_Isometric(xin, yin, xout, yout);

	xout = xout / CELL_LEPTON_W;
	yout = yout / CELL_LEPTON_H;

	xout += (ISO_TILE_PIXEL_W / 2) * MAP_CELL_H;
}


void Tactical::Cell_To_Rectangular_Centered(int xin, int yin, int & xout, int & yout)
{
	static int xoff = -1;
	static int yoff = -1;

	int x, y;
	Cell_To_Rectangular(xin, yin, x, y);

	if (xoff == -1 && yoff == -1) {
		xoff = -65536;
		yoff = 65536;
	}

	x -= xoff;
	y -= yoff;

	xout = x;
	yout = y;
}


/// <summary>
/// Returns the cell that hides the cell of this coordinate on the screen, such as a cliff in front
/// of it. If nothing hides it, the result is the cell itself.
/// </summary>
Cell Tactical::Coord_To_Cell(Coord const & coord)
{
	Cell cell = coord;
	Coord center = cell.As_Coord();

	bool isbridge = Map[cell].IsBridgeSurface;
	int baseheight = Map[cell].Height;

	Coord scan = center;
	scan.X += CELL_LEPTON_W * 6;
	scan.Y += CELL_LEPTON_H * 6;
	scan.Z = 0;

	Cell scancell = cell;
	while (true) {
		scan -= Coord(8, 8, 0);
		scancell = scan;

		CellClass *cellptr = &Map[scancell];
		int heightdiff = cellptr->Height - baseheight;
		if (isbridge) {
			heightdiff += BRIDGE_CELL_HEIGHT * cellptr->IsUnderBridge;
		}

		Cell projected = Coord(scan - Coord(heightdiff * (CELL_LEPTON_H / 2), heightdiff * (CELL_LEPTON_H / 2)));
		if (projected.X <= cell.X && projected.Y <= cell.Y) {
			return(scancell);
		}
		if (scancell == cell) {
			return(cell);
		}
	}
}


/// <summary>
/// The pixel is relative to the screen. The height of the ground and bridges are taken into
/// account.
/// </summary>
Cell Tactical::Pixel_To_Cell(Point2D const & pixel)
{
	Point2D lepton = Pixel_To_Lepton(Point2D(TacPixelX + pixel.X - TacticalRect.X, pixel.Y + TacPixelY - TacticalRect.Y));

	Coord frac = Coord_Fraction(Coord(lepton.X, lepton.Y, 0));
	Cell fallback(lepton.X / CELL_LEPTON, lepton.Y / CELL_LEPTON);

	int count = 0;

	Point2D abspixel = Coord_To_Pixel_Absolute(frac);

	int y = pixel.Y - TacticalRect.Y;
	int x = pixel.X - TacticalRect.X;

	int span = 12 * (ISO_TILE_PIXEL_H / 2);
	int scany = span + y;

	// Go up from 12 height levels below the pixel. The first cell that is high enough is in front.
	while (count < span) {
		abspixel.X = x + TacPixelX;
		abspixel.Y = scany + TacPixelY;

		Point2D scanlepton = Pixel_To_Lepton(abspixel);
		Cell cell(scanlepton.X / CELL_LEPTON, scanlepton.Y / CELL_LEPTON);

		CellClass * cellptr = &Map[cell];
		int celly = scany - cellptr->Height * (ISO_TILE_PIXEL_H / 2);

		// Use the height of the bridge where it covers the pixel.
		if (cellptr->IsUnderBridge) {
			CellClass & east = cellptr->Adjacent_Cell(FACING_E);
			CellClass & south = cellptr->Adjacent_Cell(FACING_S);

			bool bridge1 = cellptr->IsBridgeEastWest && !cellptr->Adjacent_Cell(FACING_N).IsUnderBridge;
			bool bridge2 = !cellptr->IsBridgeEastWest && !cellptr->Adjacent_Cell(FACING_W).IsUnderBridge;
			bool bridge3 = cellptr->IsBridgeEastWest && !south.IsUnderBridge;
			bool bridge4 = !cellptr->IsBridgeEastWest && !east.IsUnderBridge;
			bool bridge5 = cellptr->IsBridgeEastWest && abs(cellptr->Height - east.Height) <= 1 && !east.IsUnderBridge;
			bool bridge6 = !cellptr->IsBridgeEastWest && abs(cellptr->Height - south.Height) <= 1 && !south.IsUnderBridge;

			Coord topcoord = Coord_Whole(Coord(cellptr->CellID, 0));
			Point2D top;
			Coord_To_Pixel(topcoord, top);
			int topy = ISO_TILE_PIXEL_H * cellptr->Height / -2 + top.Y;

			if (topy <= y) {
				if (bridge3 || bridge6) {
					return(Cell(cell.X, cell.Y + 1));
				}
				if (bridge4 || bridge5) {
					return(Cell(cell.X + 1, cell.Y));
				}
			}

			if (bridge1 || bridge2) {
				int dx = x - top.X;
				int dy = y - topy;
				if ((bridge1 && dy - dx / 2 > ISO_TILE_PIXEL_H / 2) ||
					(bridge2 && dx / 2 + dy > ISO_TILE_PIXEL_H / 2)) {
					celly -= (cellptr->IsUnderBridge ? BRIDGE_CELL_HEIGHT * (ISO_TILE_PIXEL_H / 2) : 0);
				}
			} else {
				celly -= (cellptr->IsUnderBridge ? BRIDGE_CELL_HEIGHT * (ISO_TILE_PIXEL_H / 2) : 0);
			}
		}

		if (celly <= y) {
			return(cell);
		}

		scany--;
		count++;
	}

	return(fallback);
}


int Tactical::Get_Cell_Height(Coord const & coord)
{
	CellClass *cellptr = &Map[coord];
	return(cellptr->Get_Height(coord));
}


int Tactical::Get_Cell_Ramp(Coord const & coord)
{
	return(Map[coord].Ramp);
}


void Tactical::Add_Shadow_Control(ShadowControlClass control)
{
	ShadowControlClass *ctrl = new ShadowControlClass(control);
	ShadowControls.Add(ctrl);
}


CellClass * Tactical::Find_Bridge_Owner_Cell(Cell const & cell)
{
	CellClass * cellptr;
	Cell scan;
	int i;

	scan = cell + Cell(2, 0);
	for (i = 0; i < 5; ++i) {
		cellptr = &Map[scan];
		if (cellptr->IsBridgeDeck && cellptr->Overlay && cellptr->IsBridgeEastWest) {
			return(cellptr);
		}
		scan.Y++;
	}

	scan = cell + Cell(1, 0);
	for (i = 0; i < 5; ++i) {
		cellptr = &Map[scan];
		if (cellptr->IsBridgeDeck && cellptr->Overlay && cellptr->IsBridgeEastWest) {
			return(cellptr);
		}
		scan.Y++;
	}

	scan = cell + Cell(0, 2);
	for (i = 0; i < 5; ++i) {
		cellptr = &Map[scan];
		if (cellptr->IsBridgeDeck && cellptr->Overlay && !cellptr->IsBridgeEastWest) {
			return(cellptr);
		}
		scan.X++;
	}

	scan = cell + Cell(0, 1);
	for (i = 0; i < 5; ++i) {
		cellptr = &Map[scan];
		if (cellptr->IsBridgeDeck && cellptr->Overlay && !cellptr->IsBridgeEastWest) {
			return(cellptr);
		}
		scan.X++;
	}

	return(NULL);
}


void Tactical::Draw_Overlays(Rect const & area)
{
	Coord lepton = Coord(Pixel_To_Lepton(Point2D(TacPixelX, TacPixelY) + area.Top_Left() - TacticalRect.Top_Left()), 0);
	if (lepton.X < 0) lepton.X = 0;
	if (lepton.Y < 0) lepton.Y = 0;

	Cell origin = Map[lepton].CellID;

	int ycount = area.Height / (ISO_TILE_PIXEL_H / 2) + 20;
	int xcount = area.Width / ISO_TILE_PIXEL_W + 4;

	Rect cliprect = Intersect(TacticalRect, area);
	Cell base(origin.X - 2, origin.Y);

	int ix, iy;
	for (iy = ycount - 1; iy >= 0; iy--) {
		Cell step(iy / 2, (iy + 1) / 2);
		Cell cell = base + step;

		for (ix = xcount; ix > 0; ix--) {
			if (Map.In_Radar(cell)) {
				CellClass * cellptr = &Map[cell];
				if (cellptr->Overlay != OVERLAY_NONE) {
					Rect render = cellptr->Overlay_Render_Rect();
					if (Intersect(cliprect, render).Is_Valid()) {
						Point2D pixel;
						Coord_To_Pixel(Coord_Whole(cell), pixel);
						pixel.X += ISO_TILE_PIXEL_W / -2;
						cellptr->Draw_Overlay(pixel, cliprect);
					}
				}
			}
			cell += Cell(1, -1);
		}
	}

	for (iy = ycount - 1; iy >= 0; iy--) {
		Cell step(iy / 2, (iy + 1) / 2);
		Cell cell = base + step;

		for (ix = xcount; ix > 0; ix--) {
			if (Map.In_Radar(cell)) {
				CellClass * cellptr = &Map[cell];
				if (cellptr->Overlay != OVERLAY_NONE) {
					Rect shadow = cellptr->Overlay_Shadow_Render_Rect();
					if (Intersect(cliprect, shadow).Is_Valid()) {
						Point2D pixel;
						Coord_To_Pixel(Coord_Whole(cell), pixel);
						pixel.X += ISO_TILE_PIXEL_W / -2;
						cellptr->Draw_Overlay_Shadow(pixel, cliprect);
					}
				}
			}
			cell += Cell(1, -1);
		}
	}
}


void Tactical::Draw_Shroud(Rect const & area)
{
	Coord lepton = Coord(Pixel_To_Lepton(Point2D(TacPixelX, TacPixelY) + area.Top_Left() - TacticalRect.Top_Left()), 0);
	if (lepton.Y < 0) lepton.Y = 0;
	if (lepton.X < 0) lepton.X = 0;

	Cell origin = Map[lepton].CellID;

	int ycount = area.Height / (ISO_TILE_PIXEL_H / 2) + 17;
	int xcount = area.Width / ISO_TILE_PIXEL_W + 4;

	Cell base(origin.X - 2, origin.Y);

	if (MainWindow != NULL) {
		int ix, iy;
		for (iy = 0; iy < ycount; iy++) {
			Cell step(iy / 2, (iy + 1) / 2);
			Cell cell = base + step;

			for (ix = xcount; ix > 0; ix--) {
				if (Map.In_Radar(cell)) {
					CellClass * cellptr = &Map[cell];

					Coord coord = Coord_Whole(Coord(cell));
					Point2D pixel;
					Coord_To_Pixel(coord, pixel);
					pixel.X += ISO_TILE_PIXEL_W / -2;

					Rect cellrect(pixel.X, TacticalRect.Y + pixel.Y, ISO_TILE_PIXEL_W, ISO_TILE_PIXEL_H);
					Rect inter = Intersect(cellrect, area);
					Rect drawrect = Intersect(TacticalRect, inter);

					if (drawrect.Is_Valid()) {
						cellptr->Draw_Shroud_And_Fog(pixel + TacticalRect.Top_Left(), drawrect);
					}
				}
				cell += Cell(1, -1);
			}
		}
	}

	AlphaShapeClass::Draw_All(area);
}


void Tactical::Draw_Tiles(Rect const & area, Rect const & cliprect)
{
	Coord lepton = Coord(Pixel_To_Lepton(Point2D(TacPixelX, TacPixelY) + area.Top_Left() - TacticalRect.Top_Left()), 0);
	Cell origin = lepton.As_Cell();
	Cell base(origin.X - 2, origin.Y);

	int ycount = area.Height / (ISO_TILE_PIXEL_H / 2) + 17;
	int xcount = area.Width / ISO_TILE_PIXEL_W + 4;

	int ix, iy;
	for (iy = 0; iy < ycount; iy++) {
		Cell step(iy / 2, (iy + 1) / 2);
		Cell cell = base + step;

		for (ix = xcount; ix > 0; ix--) {
			if (Map.In_Radar(cell)) {
				CellClass * cellptr = &Map[cell];
				Rect render = cellptr->Cell_Render_Rect();
				Rect inter = Intersect(area, render);
				Coord coord = Coord_Whole(Coord(cell));
				Point2D pixel;
				Coord_To_Pixel(coord, pixel);
				pixel.X += ISO_TILE_PIXEL_W / -2;
				if (render.Is_Valid() && inter.Is_Valid()) {
					cellptr->Draw_It(pixel, cliprect, 0);
				}
			}
			cell += Cell(1, -1);
		}
	}
}


void Tactical::Draw_Tile_Shadows(Rect const & area, Rect const & cliprect)
{
	Coord lepton = Coord(Pixel_To_Lepton(Point2D(TacPixelX, TacPixelY) + area.Top_Left() - TacticalRect.Top_Left()), 0);
	Cell origin = lepton.As_Cell();
	Cell base(origin.X - 2, origin.Y);

	lepton = Coord(Pixel_To_Lepton(Point2D(TacPixelX, TacPixelY) + area.Top_Left() - TacticalRect.Top_Left()), 0);
	origin = Map[lepton].CellID;
	base = Cell(origin.X - 2, origin.Y + 3);

	int ycount = area.Height / (ISO_TILE_PIXEL_H / 2) + 20;
	int xcount = area.Width / ISO_TILE_PIXEL_W + 7;

	int ix, iy;
	for (iy = 0; iy < ycount; iy++) {
		Cell step(iy / 2, (iy + 1) / 2);
		Cell cell = base + step;

		for (ix = xcount; ix > 0; ix--) {
			if (Map.In_Radar(cell)) {
				Coord coord = Coord_Whole(Coord(cell));
				Point2D pixel;
				Coord_To_Pixel(coord, pixel);
				pixel.X += ISO_TILE_PIXEL_W / -2;
				Map[cell].Draw_Shadow_Cast(pixel, cliprect);
			}
			cell += Cell(1, -1);
		}
	}
}


void Tactical::Draw_Tiles(Cell const & cell, Rect const & cliprect)
{
	CellClass * basecell = &Map[cell];

	Coord coord = Coord_Whole(Coord(cell));
	Point2D screen = Coord_To_Pixel_Absolute(coord);
	if (basecell->Height < 2) {
		Point2D pixel = screen - Point2D(TacPixelX, TacPixelY);
		pixel.X -= ISO_TILE_PIXEL_W / 2;
		basecell->Draw_It(pixel, TacticalRect, 0);
	}

	int x = cell.X;
	int y = cell.Y;
	// Draw the cells in front again if they are high enough to cover this one.
	for (int level = 0; level < 24; level += 2) {
		for (int col = 0; col < 3; col++) {
			int cx = x + ((col + 1) >> 1);
			int cy = y - (col >> 1) + 1;
			if (Map.In_Radar(Cell(cx, cy))) {
				CellClass * cellptr = &Map[Cell(cx, cy)];
				bool draw = false;
				int height = cellptr->Height;
				bool overlap = false;

				if (col != 1) {
					if (height == level + 1) {
						draw = true;
						overlap = true;
					}
				} else if (height > level && height < level + 4) {
					draw = true;
					overlap = true;
				}

				if (cellptr->Elevation > 0 && !draw) {
					int diff = height - level - 1;
					if (col != 1) {
						if (diff < 0 && cellptr->Elevation + diff >= 0) {
							draw = true;
						} else {
							draw = overlap;
						}
					} else if (height - level > 0) {
						draw = overlap;
					} else {
						draw = true;
						if (cellptr->Elevation + height - level <= 0) {
							draw = overlap;
						}
					}
				}

				if (height == level) {
					if (!draw) {

						int subtile = cellptr->SubTile;
						int ittype = cellptr->ITType;
						if (ittype == ISOTILE_NONE || ittype == ISOTILE_NONE_LEGACY) {
							continue;
						}
						IsometricTileTypeClass * type = IsometricTileTypes[ittype];
						if (type == NULL) {
							continue;
						}
						IsoTileSet const * set = (IsoTileSet const *)type->Get_Image_Data();
						if (set == NULL) {
							continue;
						}
						if (subtile >= set->Tile_Count() - 1) {
							subtile = set->Tile_Count() - 1;
						}
						IsoTileRecord const * record = set->Fetch_Record_Pointer_Unsafe(subtile);
						if (record == NULL || !record->IsHasExtraData) {
							continue;
						}
					}
				} else if (!draw) {
					continue;
				}

				Cell above(cx, cy);
				coord = Coord_Whole(Coord(above));
				Point2D pixel;
				Coord_To_Pixel(coord, pixel);
				pixel.X -= ISO_TILE_PIXEL_W / 2;
				Map[above].Draw_It(pixel, TacticalRect, 0);
			}
		}
		x++;
		y++;
	}
}


void Tactical::Draw_Tile_Shadows(int, Rect const & area)
{
	Coord lepton = Coord(Pixel_To_Lepton(Point2D(TacPixelX, TacPixelY) + area.Top_Left() - TacticalRect.Top_Left()), 0);
	if (lepton.Y < 0) {
		lepton.X -= lepton.Y;
		lepton.Y = 0;
	}
	if (lepton.X < 0) {
		lepton.Y -= lepton.X;
		lepton.X = 0;
	}

	Cell origin = Map[lepton].CellID;
	Cell base(origin.X - 2, origin.Y + 3);

	int xcount = area.Width / ISO_TILE_PIXEL_W + 7;
	int ycount = area.Height / (ISO_TILE_PIXEL_H / 2) + 20;

	int ix, iy;
	for (iy = 0; iy < ycount; iy++) {
		Cell step(iy / 2, (iy + 1) / 2);
		Cell cell = base + step;

		for (ix = xcount; ix > 0; ix--) {
			if (Map.In_Radar(cell)) {
				Point2D pixel;
				Coord_To_Pixel(Coord_Whole(cell), pixel);
				pixel.X += ISO_TILE_PIXEL_W / -2;
				Map[cell].Draw_Shadow_Cast(pixel, area);
			}
			cell += Cell(1, -1);
		}
	}
}


Point2D Tactical::Clamp_Pixel_To_Tactical(Point2D const & pixel)
{
	Point2D clamped = pixel;
	if (Clamp_To_Tactical_Rect(clamped) && !Debug_Map) {
		return(clamped);
	} else {
		return(pixel);
	}
}


void Tactical::Scroll_Map(FacingType facing, int distance)
{
	static Point2D _scroll[FACING_COUNT] = 	{
		Point2D(0, -1),
		Point2D(1, -1),
		Point2D(1, 0),
		Point2D(1, 1),
		Point2D(0, 1),
		Point2D(-1, 1),
		Point2D(-1, 0),
		Point2D(-1, -1)
	};

	int & old_x = TacticalCoord.X;
	int & old_y = TacticalCoord.Y;

	int new_x = old_x + distance * _scroll[facing].X;
	int new_y = old_y + distance * _scroll[facing].Y;

	if (old_x != new_x || old_y != new_y) {
		new_x = new_x - old_x;
		new_y = new_y - old_y;
		DesiredTacticalCoord.X += new_x;
		DesiredTacticalCoord.Y += new_y;
	}
}


void Tactical::Tactical_Position_Limits(Point2D & minimum, Point2D & maximum)
{
	minimum.X = TacticalRect.Width / 2 - (ISO_TILE_PIXEL_W >> 1) * (Map.PlayRect.Width - 2 * Map.LocalRect.X);
	maximum.X = minimum.X + ISO_TILE_PIXEL_W * Map.LocalRect.Width - TacticalRect.Width;

	minimum.Y = TacticalRect.Height / 2 + (ISO_TILE_PIXEL_H >> 1) * (Map.PlayRect.Width + 2 * Map.LocalRect.Y - 5);
	maximum.Y = minimum.Y + ISO_TILE_PIXEL_H * (2 * Map.LocalRect.Height + 9) / 2 - TacticalRect.Height;
}


bool Tactical::Clamp_To_Tactical_Rect(Point2D & pixel)
{
	Point2D minimum;
	Point2D maximum;
	Tactical_Position_Limits(minimum, maximum);

	// Center the map if it is smaller than the view.
	if (maximum.X < minimum.X) {
		minimum.X = maximum.X = (minimum.X + maximum.X) / 2;
	}

	if (maximum.Y < minimum.Y) {
		minimum.Y = maximum.Y = (minimum.Y + maximum.Y) / 2;
	}

	bool clamped = false;

	if (pixel.Y < minimum.Y) {
		clamped = true;
		pixel.Y = minimum.Y;
	} else if (pixel.Y > maximum.Y) {
		pixel.Y = maximum.Y;
		clamped = true;
	}

	if (pixel.X < minimum.X) {
		pixel.X = minimum.X;
		clamped = true;
	} else if (pixel.X > maximum.X) {
		pixel.X = maximum.X;
		clamped = true;
	}

	return(clamped);
}


/***********************************************************************************************
 * DisplayClass::Cell_Shadow   -- Determine what shadow icon to use for the cell.              *
 *                                                                                             *
 *    This routine will examine the specified cell and adjacent cells to                       *
 *    determine what shadow icon to use.                                                       *
 *                                                                                             *
 * INPUT:   cell     -- The cell to examine.                                                   *
 *                                                                                             *
 *          house    -- The house whose shroud or fog is examined.                             *
 *                                                                                             *
 * OUTPUT:  Returns with the shadow icon to use. -2= all black.                                *
 *                                                -1= map cell.                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/01/1994 JLB : Created.                                                                 *
 *   04/04/1994 JLB : Revamped for new shadow icon method.                                     *
 *   04/30/1994 JLB : Converted to member function.                                            *
 *=============================================================================================*/
int Tactical::Cell_Shadow(Cell const & cell, bool fog, HouseClass const * house)
{
	static char const _shadow[1 << FACING_COUNT]={
		-1,33, 2, 2,34,37, 2, 2,
		 4,26, 6, 6, 4,26, 6, 6,
		35,45,17,17,38,41,17,17,
		 4,26, 6, 6, 4,26, 6, 6,
		 8,21,10,10,27,31,10,10,
		12,23,14,14,12,23,14,14,
		 8,21,10,10,27,31,10,10,
		12,23,14,14,12,23,14,14,

		32,36,25,25,44,40,25,25,
		19,30,20,20,19,30,20,20,
		39,43,29,29,42,46,29,29,
		19,30,20,20,19,30,20,20,
		 8,21,10,10,27,31,10,10,
		12,23,14,14,12,23,14,14,
		 8,21,10,10,27,31,10,10,
		12,23,14,14,12,23,14,14,

		 1, 1, 3, 3,16,16, 3, 3,
		 5, 5, 7, 7, 5, 5, 7, 7,
		24,24,18,18,28,28,18,18,
		 5, 5, 7, 7, 5, 5, 7, 7,
		 9, 9,11,11,22,22,11,11,
		13,13,-2,-2,13,13,-2,-2,
		 9, 9,11,11,22,22,11,11,
		13,13,-2,-2,13,13,-2,-2,

		 1, 1, 3, 3,16,16, 3, 3,
		 5, 5, 7, 7, 5, 5, 7, 7,
		24,24,18,18,28,28,18,18,
		 5, 5, 7, 7, 5, 5, 7, 7,
		 9, 9,11,11,22,22,11,11,
		13,13,-2,-2,13,13,-2,-2,
		 9, 9,11,11,22,22,11,11,
		13,13,-2,-2,13,13,-2,-2
	};

	int index = 0, value = -1;

	CellClass const * cellptr = &Map[cell];

	if (fog) {
		/*
		**	Presume solid black if that is what is here already.
		*/
		if (!cellptr->IsFogVisible[house] && !cellptr->IsFogMapped[house]) value = -2;

		if (cellptr->IsFogMapped[house] /*&& !cellptr->IsFogVisible*/) {
			/*
			**	Build an index into the lookup table using all 8 surrounding cells.
			**	We're mapping a revealed cell and we only care about the existence
			**	of black cells.  Bit numbering starts at the upper-right corner and
			**	goes around the cell clockwise, so 0x80 = directly north.
			*/
			Cell c;
			c = cell + Cell(-1, -1);
			if (!Map[c].IsFogMapped[house]) index |= 0x40;
			c = cell + Cell(+0, -1);
			if (!Map[c].IsFogMapped[house]) index |= 0x80;
			c = cell + Cell(+1, -1);
			if (!Map[c].IsFogMapped[house]) index |= 0x01;
			c = cell + Cell(-1, +0);
			if (!Map[c].IsFogMapped[house]) index |= 0x20;
			c = cell + Cell(+1, +0);
			if (!Map[c].IsFogMapped[house]) index |= 0x02;
			c = cell + Cell(-1, +1);
			if (!Map[c].IsFogMapped[house]) index |= 0x10;
			c = cell + Cell(+0, +1);
			if (!Map[c].IsFogMapped[house]) index |= 0x08;
			c = cell + Cell(+1, +1);
			if (!Map[c].IsFogMapped[house]) index |= 0x04;

			value = _shadow[index];
		}
	} else {

		/*
		**	Presume solid black if that is what is here already.
		*/
		if (!cellptr->IsVisible[house] && !cellptr->IsMapped[house]) value = -2;

		if (cellptr->IsMapped[house] /*&& !cellptr->IsVisible*/) {
			/*
			**	Build an index into the lookup table using all 8 surrounding cells.
			**	We're mapping a revealed cell and we only care about the existence
			**	of black cells.  Bit numbering starts at the upper-right corner and
			**	goes around the cell clockwise, so 0x80 = directly north.
			*/
			Cell c;
			c = cell + Cell(-1, -1);
			if (!Map[c].IsMapped[house]) index |= 0x40;
			c = cell + Cell(+0, -1);
			if (!Map[c].IsMapped[house]) index |= 0x80;
			c = cell + Cell(+1, -1);
			if (!Map[c].IsMapped[house]) index |= 0x01;
			c = cell + Cell(-1, +0);
			if (!Map[c].IsMapped[house]) index |= 0x20;
			c = cell + Cell(+1, +0);
			if (!Map[c].IsMapped[house]) index |= 0x02;
			c = cell + Cell(-1, +1);
			if (!Map[c].IsMapped[house]) index |= 0x10;
			c = cell + Cell(+0, +1);
			if (!Map[c].IsMapped[house]) index |= 0x08;
			c = cell + Cell(+1, +1);
			if (!Map[c].IsMapped[house]) index |= 0x04;

			value = _shadow[index];
		}
	}
	return(value);
}


bool Tactical::Is_Cell_Visible(Cell const & cell)
{
	Point2D point = Point2D(cell.X, cell.Y);
	if (VisibleCellRect.Is_Point_Within(point)) {
		return(true);
	}
	return(false);
}


void Tactical::Update_Visible_Cells(void)
{
	TacPixelX = TacticalCoord.X;
	TacPixelY = TacticalCoord.Y;
	TacPixelX -= TacticalDimensions.Width / 2;
	TacPixelY -= TacticalDimensions.Height / 2;

	Point2D lepton = Pixel_To_Lepton(Point2D(TacPixelX - ISO_TILE_PIXEL_W, TacPixelY - ISO_TILE_PIXEL_H));

	VisibleCellRect.X = lepton.X / CELL_LEPTON;
	VisibleCellRect.Y = lepton.Y / CELL_LEPTON;
	VisibleCellRect.Width = TacticalDimensions.Width / ISO_TILE_PIXEL_W + 2;
	VisibleCellRect.Height = TacticalDimensions.Height / (ISO_TILE_PIXEL_H / 2) + 4;
}


static void Render_Move_Flashes(LayerType layer)
{
	for (MoveFlashClass const & anim : MoveFlashClass::All()) {
		if (anim.In_Which_Layer() != layer || anim.Is_Delayed()) {
			continue;
		}

		if (MainWindow && !Debug_Map && Map.Is_Fogged(anim.Center_Coord()) && anim.Class_Of()->IsShouldFogRemove) {
			continue;
		}

		Point2D point;
		if (TacticalMap->Coord_To_Pixel(anim.Center_Coord(), point)) {
			anim.Draw_It(point, TacticalRect);
		}
	}
}


void Tactical::Draw_Objects(bool forced)
{
	struct Decorated {
		ObjectClass * Object;
		Point2D Pixel;
	};
	static std::vector<Decorated> decorated;
	decorated.clear();

	for (int layer = LAYER_FIRST; layer < LAYER_COUNT; layer++) {

		if (layer == LAYER_GROUND) {
			// On the ground, they are drawn below the units.
			Render_Move_Flashes((LayerType)layer);
		}

		for (int index = 0; index < DisplayClass::Layer[layer].Count(); index++) {
			ObjectClass * obj = DisplayClass::Layer[layer][index];
			RTTIType rtti = obj->RTTI;

			if (rtti == RTTI_BUILDING) {
				Point2D pixel;
				if (TacticalMap->Coord_To_Pixel(obj->Center_Coord(), pixel)) {
					obj->Draw_Pre_Render(pixel, TacticalRect);
					decorated.push_back({obj, pixel});
				}
				// Only draw the extras. Render_Buildings has already drawn the building.
				obj->Render(TacticalRect, forced, true);
			}
			else if (rtti == RTTI_TERRAIN && !((TerrainClass *)obj)->Is_Animating()) {

				// Render_Terrain has already drawn it.
				continue;
			}
			else if (rtti == RTTI_TERRAIN) {

				if (MainWindow && !Debug_Map && Map.Is_Fogged(obj->PositionCoord)) {
					continue;
				}
				obj->Render(TacticalRect, forced, false);
			}
			else if (rtti == RTTI_ANIM) {

				AnimClass * anim = (AnimClass *)obj;
				if (MainWindow && !Debug_Map && Map.Is_Fogged(anim->Center_Coord())
					&& !anim->IsBuildingAnim && anim->Class->IsShouldFogRemove) {
					continue;
				}
				anim->Render(TacticalRect, forced, false);
			}
			else {

				if (rtti == RTTI_UNIT || rtti == RTTI_AIRCRAFT || rtti == RTTI_INFANTRY) {

					obj->Destination_Coord();
					obj->PositionCoord;

					if (MainWindow && !Debug_Map && Scen->Special.IsFogOfWar && Map.Is_Fogged(obj->PositionCoord)) {
						continue;
					}
				}

				Point2D pixel;
				if (TacticalMap->Coord_To_Pixel(obj->Center_Coord(), pixel)) {
					obj->Draw_Pre_Render(pixel, TacticalRect);
					obj->Render(TacticalRect, forced, false);
					decorated.push_back({obj, pixel});
				}
			}
		}

		if (layer != LAYER_GROUND) {
			Render_Move_Flashes((LayerType)layer);
		}
	}

	// Draw selection brackets, health bars and so on above all objects.
	for (Decorated const & entry : decorated) {
		entry.Object->Draw_Post_Render(entry.Pixel, TacticalRect);
	}

	for (int bindex = 0; bindex < Buildings.Count(); bindex++) {
		BuildingClass * bptr = Buildings[bindex];
		if (bptr->IsDown) {
			Point2D pixel;
			if (Coord_To_Pixel(bptr->Render_Coord(), pixel)) {
				Rect rect = TacticalRect;
				bptr->Draw_Overlays(pixel, rect);
			}
		}
	}
}


void Tactical::Draw_Terrain(bool forced, Rect const & area, Rect const & cliprect)
{
	Rect inter = Intersect(area, cliprect);
	for (int i = DisplayClass::Layer[LAYER_GROUND].Count() - 1; i >= 0; i--) {
		ObjectClass * obj = DisplayClass::Layer[LAYER_GROUND][i];
		if (obj->RTTI == RTTI_TERRAIN && !obj->Is_Inactive() && !((TerrainClass*)obj)->Is_Animating()) {
			Rect render = obj->Get_Render_Rect() + Point2D(TacticalRect.X, TacticalRect.Y);
			if (render.Is_Overlapping(inter)) {
				Rect clip = cliprect;
				obj->Render(clip, forced, false);
				obj->IsToDisplay = false;
			}
		}
	}
}


void Tactical::Draw_Fogged_Objects(Rect const & area)
{
	::Draw_Fogged_Objects(area);
}


void Tactical::Draw_Buildings(bool forced, Rect const & area, Rect const & cliprect)
{
	Rect inter = Intersect(area, cliprect);
	for (int i = 0; i < DisplayClass::Layer[LAYER_GROUND].Count(); i++) {
		ObjectClass * obj = DisplayClass::Layer[LAYER_GROUND][i];
		if (obj->RTTI == RTTI_BUILDING && (!((BuildingClass*)obj)->IsFogged || Debug_Map)) {
			Rect render = obj->Get_Render_Rect() + Point2D(TacticalRect.X, TacticalRect.Y);
			if (render.Is_Overlapping(inter)) {
				Rect clip = cliprect;
				obj->Render(clip, forced, false);
				obj->IsToDisplay = false;
			}
		}
	}
}


void Tactical::Register_Dirty_Buildings(Rect area)
{
	for (int i = 0; i < DisplayClass::Layer[LAYER_GROUND].Count(); i++) {
		ObjectClass * obj = DisplayClass::Layer[LAYER_GROUND][i];
		if (obj->RTTI == RTTI_BUILDING && obj->IsToDisplay) {
			Rect render = obj->Get_Render_Rect();
			if (area.Is_Overlapping(render + Point2D(TacticalRect.X, TacticalRect.Y))) {
				Register_Dirty_Area(render);
				obj->IsToDisplay = false;
			}
		}
	}
}


bool Tactical::Contains_Selectable_Buildings(Rect rect)
{
	Point2D top_left;
	Point2D bottom_right;
	top_left.X = rect.X + TacPixelX;
	top_left.Y = rect.Y + TacPixelY;
	bottom_right.X = rect.X + TacPixelX + rect.Width;
	bottom_right.Y = rect.Y + TacPixelY + rect.Height;

	for (int i = 0; i < Buildings.Count(); i++) {
		BuildingClass * bptr = Buildings[i];
		if (bptr->IsActive && bptr->IsToDisplay && bptr->IsDown) {
			Point2D point = Coord_To_Pixel_Absolute(bptr->Render_Coord());
			if (point.X >= top_left.X && point.X <= bottom_right.X && point.Y >= top_left.Y && point.Y <= bottom_right.Y) {
				return(true);
			}
		}
	}
	return(false);
}


void Tactical::Add_Buildings_To_Selectable(Rect rect)
{
	Point2D top_left;
	Point2D bottom_right;
	top_left.X = rect.X + TacPixelX;
	top_left.Y = rect.Y + TacPixelY;
	bottom_right.X = rect.X + TacPixelX + rect.Width;
	bottom_right.Y = rect.Y + TacPixelY + rect.Height;

	for (int i = 0; i < Buildings.Count(); i++) {
		BuildingClass *bptr = Buildings[i];
		if (bptr->IsActive  && bptr->IsDown && !bptr->Class->IsInvisibleInGame) {
			Point2D point = Coord_To_Pixel_Absolute(bptr->PositionCoord);
			if (point.X >= top_left.X && point.X <= bottom_right.X && point.Y >= top_left.Y && point.Y <= bottom_right.Y) {
				Add_To_Selectables(bptr, point - Point2D(TacPixelX, TacPixelY));
			}
		}
	}
}


/// <summary>
/// Call this in every frame while drawing, because Render clears the list. Only objects in it can
/// be selected with the mouse.
/// </summary>
bool Tactical::Add_To_Selectables(ObjectClass * object, Point2D point)
{
	if (point.X >= -32 && point.X <= TacticalRect.Width + 32 && point.Y >= -32 && point.Y <= TacticalRect.Height + 32) {
		SelectableObjects.push_back({object, point + Point2D(TacPixelX, TacPixelY)});
		return(true);
	}
	return(false);
}


void Tactical::Start_Rubber_Band(Point2D const & point)
{
	if (RubberBandStart == Point2D(0, 0)) {
		RubberBandStart = point;
		RubberBandEnd = point;
	}
}


void Tactical::Modify_Rubber_Band(Point2D const & point)
{
	if (RubberBandStart != Point2D(0, 0)) {
		RubberBandEnd = point;
	}
}


void Tactical::Select_Rubber_Band(void (*select_callback)(ObjectClass * object))
{
	if (RubberBandStart != Point2D(0, 0)) {

		Point2D start = RubberBandStart;
		Point2D end = RubberBandEnd;

		/*
		**	Ensure that coordinate number one represents the upper left corner
		**	and coordinate number two represents the lower right corner.
		*/
		if (start.X > end.X) {
			std::swap(start.X, end.X);
		}
		if (start.Y > end.Y) {
			std::swap(start.Y, end.Y);
		}

		Select_These(Rect(start, end.X - start.X + 1, end.Y - start.Y + 1), select_callback);
		RubberBandStart = Point2D(0, 0);
	}
}


void Tactical::End_Rubber_Band(void)
{
	RubberBandStart = Point2D(0, 0);
	RubberBandEnd = Point2D(0, 0);
}


void Tactical::Draw_Rubber_Band(void)
{
	if (RubberBandStart != Point2D(0, 0)) {

		Point2D start = RubberBandStart;
		Point2D end = RubberBandEnd;

		/*
		**	Ensure that coordinate number one represents the upper left corner
		**	and coordinate number two represents the lower right corner.
		*/
		if (end.X < start.X) {
			std::swap(start.X, end.X);
		}
		if (end.Y < start.Y) {
			std::swap(start.Y, end.Y);
		}

		int w = (end.X - start.X) + 1;
		int h = (end.Y - start.Y) + 1;
		int color = NormalDrawer->Convert_Pixel(15);
		Rect rect(start, w, h);
		LogicalSurface->Draw_Rect(TacticalRect, rect, color);
	}
}


/// <summary>
/// Returns FACING_NONE if the view can't scroll in this direction. Any other result is the opposite
/// of the direction in which it can.
/// </summary>
FacingType Tactical::Scroll_Dir(FacingType dir)
{
	static Point2D _scroll[FACING_COUNT] = 	{
		Point2D(0, -1),
		Point2D(1, -1),
		Point2D(1, 0),
		Point2D(1, 1),
		Point2D(0, 1),
		Point2D(-1, 1),
		Point2D(-1, 0),
		Point2D(-1, -1)
	};

	static FacingType _newdir[9] = {
		FACING_NW, FACING_N, FACING_NE,
		FACING_W, FACING_NONE, FACING_E,
		FACING_SW, FACING_S, FACING_SE
	};

	Point2D oldpos = TacticalCoord;
	Point2D newpos = oldpos + _scroll[dir];

	if (newpos != oldpos) {
		Point2D diff = TacticalCoord - Clamp_Pixel_To_Tactical(newpos);
		return(_newdir[(diff.Y + 1) * 3 + diff.X + 1]);
	}
	return(dir);
}


Cell Tactical::Clamp_Cursor_To_Tactical(Cell const & cell, Cell const * list)
{
	return(cell);
}


void Tactical::Noop(int)
{

}


/// <summary>
/// The point is relative to the tactical view. If no object is close to it, the result is the
/// object in the cell.
/// </summary>
ObjectClass * Tactical::Get_Selectable_Object(Point2D const & point)
{
	ObjectClass * best = NULL;
	unsigned int bestdist = -1;

	Point2D pixel;
	pixel.X = point.X + TacPixelX;
	pixel.Y = point.Y + TacPixelY;

	for (int index = 0; index < (int)SelectableObjects.size(); index++) {
		Selectable & sel = SelectableObjects[index];
		ObjectClass * obj = sel.Object;

		if (obj != NULL) {

			TechnoClass const * tech = Dynamic_Cast<TechnoClass const *>((AbstractClass const *)obj);
			bool pass = false;

			if (tech != NULL) {
				if (obj->IsActive && !tech->IsInLimbo) {
					if (PlayerPtr->Is_Ally(tech) || tech->Cloak != CLOAKED || tech->Is_Sensed_By_Player()) {
						pass = true;
					}
				}
			}

			if (tech == NULL) {
				if (obj->Class_Of() != NULL && obj->Class_Of()->RTTI == RTTI_TERRAINTYPE) {
					TerrainTypeClass * type = (TerrainTypeClass *)obj->Class_Of();
					if (type->IsVeinhole) {
						pass = true;
					}
				}
			}

			if (pass) {
				Point2D pos = sel.Position - pixel;
				// The squared distance in pixels. Vertical distances count less.
				unsigned int dist = int(double(pos.X * pos.X) + double(pos.Y * pos.Y) * 0.5);
				if (dist < bestdist && dist < 200) {
					bestdist = dist;
					best = obj;
				}
			}
		}
	}
	if (best != NULL) {
		return(best);
	}

	Cell cell = Pixel_To_Cell(TacticalRect.Top_Left() + point);
	return(Map[cell].Cell_Occupier());
}


void Tactical::Detach(AbstractClass const * target, bool all)
{
	for (int index = 0; index < (int)SelectableObjects.size(); index++) {
		Selectable & sel = SelectableObjects[index];
		if (sel.Object == (ObjectClass *)target) {
			sel.Object = NULL;
		}
	}
}


/***********************************************************************************************
 * DisplayClass::Select_These -- All selectable objects in region are selected.                *
 *                                                                                             *
 *    Use this routine to simultaneously select all objects within the coordinate region       *
 *    specified. This routine is used by the multi-select rubber band handler.                 *
 *                                                                                             *
 * INPUT:   coord1   -- Coordinate of one corner of the selection region.                      *
 *                                                                                             *
 *          coord2   -- The opposite corner of the selection region.                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *   04/25/1995 JLB : Limited to non-building type.                                            *
 *   03/06/1996 JLB : Allows selection of aircraft with bounding box.                          *
 *=============================================================================================*/
void Tactical::Select_These(Rect const & rect, void (*select_callback)(ObjectClass * object))
{
	AllowVoice = true;

	if (rect.Is_Valid()) {

		for (int index = 0; index < (int)SelectableObjects.size(); index++) {
			Selectable & sel = SelectableObjects[index];
			ObjectClass * obj = sel.Object;

			if (obj == NULL || !obj->IsActive) {
				continue;
			}

			Point2D pos = sel.Position - Point2D(TacPixelX, TacPixelY);

			/*
			**	Only try to select objects that are owned by the player, are allowed to be
			**	selected, and are within the bounding box.
			*/
			if (!rect.Is_Point_Within(pos)) {
				continue;
			}

			if (select_callback == NULL) {

				bool force = false;

				// Buildings are only selected if they can undeploy and aren't Construction Yards.
				if (obj->RTTI == RTTI_BUILDING) {
					BuildingTypeClass * type = ((BuildingClass *)obj)->Class;
					if (type->UndeploysInto && !type->IsConstructionYard) {
						force = true;
					}
				}

				HouseClass * hptr = obj->Owner_HouseClass();
				if (hptr != NULL && hptr->Is_Player_Commanded() &&
					obj->Class_Of()->IsSelectable &&
					(obj->RTTI != RTTI_BUILDING || force)) {
					if (obj->Select()) {
						AllowVoice = false;
					}
				}
			} else {
				select_callback(sel.Object);
			}
		}
	}
	AllowVoice = true;
}


/***********************************************************************************************
 * DisplayClass::Flag_Cell -- Flag the specified cell to be redrawn.                           *
 *                                                                                             *
 *    This will flag the cell to be redrawn.                                                   *
 *                                                                                             *
 * INPUT:   cell  -- The cell to be flagged.                                                   *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/20/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void Tactical::Flag_Cell(CellClass & cell)
{
	if (Map.DrawFlags == GS_REDRAW_DIRTY && cell.LastRedrawFrame != Frame && cell.IsMapped[PlayerPtr]) {
		cell.LastRedrawFrame = Frame;

		Coord coord = cell.Cell_Coord();

		Coord ground = Coord(coord.X, coord.Y, 0);

		Point2D pixel;
		if (cell.IsMapped[PlayerPtr] && cell.IsVisible[PlayerPtr]) {
			Coord_To_Pixel(ground, pixel);
		} else {
			pixel = Coord_To_Pixel_Absolute(ground);
			pixel -= Point2D(TacPixelX, TacPixelY);
		}

		if (pixel.X >= TacticalRect.X - ISO_TILE_PIXEL_W / 2
			&& pixel.Y >= -ISO_TILE_PIXEL_H
			&& pixel.X <= TacticalRect.X + TacticalRect.Width + ISO_TILE_PIXEL_W / 2
			&& pixel.Y <= TacticalRect.Y + TacticalRect.Height + ISO_TILE_PIXEL_H / 2) {

			CellRedraw.push_back(&cell);
			IsToRedraw = true;
		}
	}
}


void Tactical::Reset_Dirty_Rectangles(void)
{
	while (DirtyAreas.Count() > 0) {
		DirtyAreas.Delete_Index(0);
	}
}


void Tactical::Draw_Rally_Points(bool inshroud)
{
	static bool _pattern[16] = {
		true,
		true,
		true,
		true,
		true,
		false,
		false,
		false,
		true,
		true,
		true,
		true,
		true,
		false,
		false,
		false
	};

	int phase = (0x7FFFFFFF - Frame) % TICKS_PER_SECOND;

	for (int index = CurrentObject.Count() - 1; index >= 0; index--) {

		ObjectClass * object = CurrentObject[index];

		if (object->What_Am_I() != RTTI_BUILDING) {
			continue;
		}

		BuildingClass * building = (BuildingClass *)object;

		if (!building->IsActive) {
			continue;
		}

		if (!building->IsSelected) {
			continue;
		}

		if (building->House != PlayerPtr) {
			continue;
		}

		if (!building->Is_Move_Override()) {
			continue;
		}

		if (building->ArchiveTarget == NULL) {
			continue;
		}

		if (building->CurrentMission == MISSION_DECONSTRUCTION) {
			continue;
		}

		Point2D start;
		Coord_To_Pixel(building->Center_Coord(), start);
		start += Point2D(TacticalRect.X, TacticalRect.Y);

		Coord rally = building->ArchiveTarget->Center_Coord();
		rally.Z = Map.Get_Height_GL(rally);
		if (Map[rally].IsUnderBridge) {
			rally.Z += BRIDGE_LEPTON_HEIGHT;
		}

		Point2D end;
		Coord_To_Pixel(rally, end);
		end += Point2D(TacticalRect.X, TacticalRect.Y);

		if (Clip_Line_To_Rect(start, end, TacticalRect)) {
			LogicalSurface->Draw_Masked_Dashed_Line(start, end, DSurface::Build_Hicolor_Pixel(0, 255, 0), _pattern, phase, inshroud);
		}
	}
}


static bool Draw_WaypointPoint_Line_Style[16] = {
	true,
	true,
	true,
	true,
	true,
	false,
	false,
	false,
	true,
	true,
	true,
	true,
	true,
	false,
	false,
	false
};


void Tactical::Draw_Waypoints(bool inshroud)
{
	int phase = (0x7FFFFFFF - Frame) % TICKS_PER_SECOND;
	int frame = Map.Get_Mouse_Start_Frame(MOUSE_WAYPOINT);
	frame += WaypointAnimCounter % Map.Get_Mouse_Frame_Count(MOUSE_WAYPOINT);

	if (Debug_Map) {
		return;
	}

	// Update_Waypoint_Color changes these eight colors of MouseDrawer. We restore them at the end.
	int * dashtable = (int *)((unsigned short *)MouseDrawer->Get_Translate_Table() + 1);
	int dashsave0 = dashtable[0];
	int dashsave1 = dashtable[1];
	int dashsave2 = dashtable[2];
	int dashsave3 = dashtable[3];

	ShapeSet const * mouseshapes = (ShapeSet const *)MixFileClass::Retrieve("MOUSE.SHP");
	int coloridx = TheaterClass::As_Reference(Scen->Theater).IsArctic ? BLACK : LTGREY;

	for (PathType path = PATH_FIRST; path < PATH_COUNT; path++) {
		PlayerPtr->Ensure_Path(path);

		int count = PlayerPtr->Paths[path]->Waypoint_Count();
		if (count != 0) {
			Map.Update_Waypoint_Color(path);
		}

		for (int index = 0; index < count; index++) {
			WaypointClass * waypoint = PlayerPtr->Paths[path]->Get_Waypoint(index);

			Point2D pixel;

			bool onscreen = false;
			if (Coord_To_Pixel(waypoint->Location, pixel)) {
				if (inshroud) {
					onscreen = Map.Is_Shrouded(waypoint->Location);
				} else {
					onscreen = !Map.Is_Shrouded(waypoint->Location);
				}
			}

			pixel.Y += TacticalRect.Y;

			if (onscreen) {
				Point2D cursor(pixel.X, pixel.Y - (TacticalRect.Y + 1));
				Draw_Shape(*LogicalSurface, *MouseDrawer, mouseshapes, frame, cursor, TacticalRect, (ShapeFlags_Type)(SHAPE_CENTER | SHAPE_WIN_REL));

				static char buffer[4];
				sprintf(buffer, "%d", index);
				Point2D label(pixel.X - 1, pixel.Y - (TacticalRect.Y + 1) - 25);
				Simple_Text_Print(buffer, *LogicalSurface, TacticalRect, label, ColorSchemes[coloridx], 0, (TextPrintType)(TPF_CENTER | TPF_EFNT), 1);
			}

			WaypointClass * next = PlayerPtr->Paths[path]->Get_Next_Waypoint(waypoint);
			if (next != NULL) {
				Point2D nextpixel;
				Coord_To_Pixel(next->Location, nextpixel);
				nextpixel.Y += TacticalRect.Y;

				if (Clip_Line_To_Rect(pixel, nextpixel, TacticalRect)) {
					unsigned color = MouseDrawer->Convert_Pixel(3);
					if (path == PlayerPtr->SelectedPath) {
						phase = LogicalSurface->Draw_Masked_Dashed_Line(pixel, nextpixel, color, Draw_WaypointPoint_Line_Style, phase, inshroud);
					} else {
						LogicalSurface->Draw_Masked_Line(pixel, nextpixel, color, inshroud);
					}
				}
			}
		}
	}

	dashtable[0] = dashsave0;
	dashtable[1] = dashsave1;
	dashtable[2] = dashsave2;
	dashtable[3] = dashsave3;
}


void Tactical::Debug_Draw_Occupier_Links(void)
{
	Map.Reset_Iterator();
	CellClass *cellptr = Map.Iterate();
	int ocolor1 = DSurface::Build_Hicolor_Pixel(255, 255, 0);
	int lcolor = DSurface::Build_Hicolor_Pixel(255, 0, 255);
	int ocolor2 = DSurface::Build_Hicolor_Pixel(0, 255, 255);
	while (cellptr != NULL) {
		ObjectClass *object;

		object = cellptr->Cell_Occupier(false);
		if (object != NULL) {
			Coord coord1 = cellptr->Cell_Coord();
			Point2D start;
			Coord_To_Pixel(coord1, start);
			Coord coord2 = object->Center_Coord();
			Point2D end;
			Coord_To_Pixel(coord2, end);
			Rect rect(start - Point2D(1, 1), 3, 3);
			LogicalSurface->Fill_Rect(TacticalRect, rect, ocolor1);
			LogicalSurface->Draw_Line(TacticalRect, start, end, ocolor1);
		}

		object = cellptr->Cell_Occupier(true);
		if (object != NULL) {
			Coord coord1 = cellptr->Cell_Coord();
			Point2D start;
			Coord_To_Pixel(coord1, start);
			start.Y -= CELL_PIXEL_H;
			Coord coord2 = object->Center_Coord();
			Point2D end;
			Coord_To_Pixel(coord2, end);
			Rect rect(start - Point2D(1, 1), 3, 3);
			LogicalSurface->Fill_Rect(TacticalRect, rect, ocolor2);
			LogicalSurface->Draw_Line(TacticalRect, start, end, ocolor2);
		}
		cellptr = Map.Iterate();
	}

	for (int i = Objects.Count() - 1; i >= 0; i--) {
		ObjectClass *object = Objects[i];
		if (object->Next != NULL) {
			Coord coord1 = object->Center_Coord();
			Point2D start;
			Coord_To_Pixel(coord1, start);
			Coord coord2 = object->Next->Center_Coord();
			Point2D end;
			Coord_To_Pixel(coord2, end);
			LogicalSurface->Draw_Line(TacticalRect, start, end, lcolor);
		}
	}
}


void Tactical::Debug_Draw_Occupation_Flags(void)
{
	Map.Reset_Iterator();
	CellClass *cellptr = Map.Iterate();
	int color = DSurface::Build_Hicolor_Pixel(255, 255, 0);
	while (cellptr != NULL) {
		Rect render = cellptr->Cell_Render_Rect();
		Rect inter = Intersect(render, TacticalRect);
		if (inter.Is_Valid()) {
			Coord coord = cellptr->Cell_Coord();
			Point2D abspixel = Coord_To_Pixel_Absolute(coord);

			Rect rect(Point2D(0, TacticalRect.Y) + (abspixel - Point2D(TacPixelX + 2, TacPixelY + 2)), 4, 4);

			if (cellptr->Flag.Occupy.NE) {
				LogicalSurface->Fill_Rect(rect + Point2D(10, 0), color);
			}
			if (cellptr->Flag.Occupy.SE) {
				LogicalSurface->Fill_Rect(rect + Point2D(0, 6), color);
			}
			if (cellptr->Flag.Occupy.SW) {
				LogicalSurface->Fill_Rect(rect + Point2D(-10, 0), color);
			}
			if (cellptr->Flag.Occupy.Building || cellptr->Flag.Occupy.Monolith || cellptr->Flag.Occupy.Vehicle) {
				LogicalSurface->Fill_Rect(rect, color);
			}

			if (cellptr->BridgeFlag.Occupy.NE) {
				LogicalSurface->Fill_Rect(rect + Point2D(10, -(CELL_PIXEL_H / 4) * BRIDGE_CELL_HEIGHT), color);
			}
			if (cellptr->BridgeFlag.Occupy.SE) {
				LogicalSurface->Fill_Rect(rect + Point2D(0, 6 - (CELL_PIXEL_H / 4) * BRIDGE_CELL_HEIGHT), color);
			}
			if (cellptr->BridgeFlag.Occupy.SW) {
				LogicalSurface->Fill_Rect(rect + Point2D(-10, -(CELL_PIXEL_H / 4) * BRIDGE_CELL_HEIGHT), color);
			}
			if (cellptr->BridgeFlag.Occupy.Building || cellptr->BridgeFlag.Occupy.Monolith || cellptr->BridgeFlag.Occupy.Vehicle) {
				LogicalSurface->Fill_Rect(rect + Point2D(0, -(CELL_PIXEL_H / 4) * BRIDGE_CELL_HEIGHT), color);
			}
		}
		cellptr = Map.Iterate();
	}
}


bool Tactical::Draw_3D_Line(Coord const & coord1, Coord const & coord2, int color, bool write_depth)
{
	Point2D start;
	Coord_To_Pixel(coord1, start);
	Point2D end;
	Coord_To_Pixel(coord2, end);

	LogicalSurface->Draw_Depth_Shaded_Line(TacticalRect, start, end, color,
		14 - Z_Lepton_To_Pixel(coord1.Z), 14 - Z_Lepton_To_Pixel(coord2.Z), write_depth);
	return(true);
}


ClassID Tactical::Class_ID(void) const
{
	return(ClassID_TacticalMapClass);
}


bool Tactical::Save(SaveStreamClass & stream, bool)
{
	Serialize(stream);
	return(!stream.Was_Error());
}


bool Tactical::Load(SaveStreamClass & stream)
{
	char const * const outertype = stream.Context_Type();
	SwizzleIDType const outerid = stream.Context_ID();
	stream.Set_Context(typeid(*this).name(), 0);
	Serialize(stream);
	stream.Set_Context(outertype, outerid);

	return(!stream.Was_Error());
}


void Tactical::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(ScreenText);
	stream.Serialize(LastAIFrame);
	stream.Serialize(TacPixelX);
	stream.Serialize(TacPixelY);
	stream.Serialize(LastTacPixelX);
	stream.Serialize(LastTacPixelY);
	stream.Serialize(ZoomFactor);
	stream.Serialize(MoveFrom);
	stream.Serialize(MoveTo);
	stream.Serialize(MoveSpeed);
	stream.Serialize(MoveFactor);
	stream.Serialize(CellRedraw);
	stream.Serialize(TacticalCoord);
	stream.Serialize(LastTacticalCoord);
	stream.Serialize(DesiredTacticalCoord);
	stream.Serialize(IsFirstRender);
	stream.Serialize(IsToRedraw);
	stream.Serialize(VisibleCellRect);
	stream.Serialize(RubberBandStart);
	stream.Serialize(RubberBandEnd);
	stream.Serialize(WaypointAnimCounter);
	stream.Serialize(WaypointAnimTimer);
}


void Tactical::Draw_Radial_Indicators(void)
{
	for (int i = 0; i < CurrentObject.Count(); i++) {
		ObjectClass * obj = CurrentObject[i];
		if (obj->Class_Of() && obj->Class_Of()->IsHasRadialIndicator) {
			obj->Draw_Radial_Indicator();
		}
	}
}
