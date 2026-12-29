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

/* $Header: /CounterStrike/RADAR.H 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : RADAR.H                                                      *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 12/15/94                                                     *
 *                                                                                             *
 *                  Last Update : December 15, 1994 [JLB]                                      *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "coord.h"
#include "display.h"
#include "stimer.h"
#include "timer.h"

#include <map>
#include <utility>
#include <vector>

#include "bsize.hh"

class DSurface;
class BSurface;
struct VQHandle;
template<class T> class DynamicVectorClass;

typedef DynamicVectorClass<Point2D> FOUNDATION_LIST;

class RadarTrackingClass
{
	public:
		bool Track(Point2D const & pixel, TechnoClass * object, bool head);
		bool Untrack(Point2D const & pixel, TechnoClass * object);

		TechnoClass * First(Point2D const & pixel) const;
		TechnoClass * Last(Point2D const & pixel) const;

		void Clear(void) { Blips.clear(); }

		template<typename T>
		void For_Each_Pixel(T visit) const
		{
			for (auto const & [pixel, objects] : Blips) {
				visit(Point2D(pixel.first, pixel.second), objects.front());
			}
		}

	private:
		std::map<std::pair<int, int>, std::vector<TechnoClass *>> Blips;
};

class RadarClass: public DisplayClass
{
		typedef DisplayClass BASECLASS;
		friend class RadarEventClass;

	public:
		virtual void Serialize(SaveStreamClass & stream) override;

	public:
		RadarClass(void);
		virtual ~RadarClass(void) override;

		/*
		**	The dimensions and coordinates of the radar map.
		*/
		int RadX;
		int RadY;
		int RadWidth;
		int RadHeight;
		int RadOffX;
		int RadOffY;
		int RadIWidth;
		int RadIHeight;
		int RadPWidth;
		int RadPHeight;

		/*
		**	Initialization
		*/
		virtual void One_Time(void) override;   // One-time inits
		virtual void Init_Clear(void) override; // Clears all to known state

		void Post_Load_Radar_Fixup(void);

		virtual bool Map_Cell(Cell const & cell, HouseClass * house) override;
		virtual Cell Click_Cell_Calc(Point2D const & point) const;
		virtual void AI(KeyNumType & input, Point2D const & xy) override;
		virtual void Draw_It(bool complete=false) override;
		virtual void Reposition_Sidebar(void) override;
		virtual void Set_Map_Dimensions(Rect const & size, bool, int cell_height, bool) override;
		virtual void Set_Local_Dimensions(Rect const & size) override;
		virtual void Set_Tactical_Position(Coord const & coord);
		virtual void Init_For_House(void);

		void Radar_Activate(int control);
		void Radar_Background(Cell const & cell);
		Point2D Coord_To_Radar_Pixel(Coord const & coord, bool clip);
		bool Cell_On_Radar(Cell const & cell);
		bool Is_Radar_Active(void);
		bool Is_Radar_Tactical(void);
		bool Is_Radar_Existing(void);

		void Flag_Background_Update(Cell const & cell) {Radar_Background(cell); }

		void Noop(int, int);
		void Compute_Radar_Image(void);
		Rect Compute_Background(Rect const & cell_rect, Rect & update_rect, bool fill_in);
		void Fill_In_Background(Rect const & cell_rect, Rect const & update_rect);
		Rect Cell_Radar_Rect(Cell const & cell);
		Rect Cell_To_Radar_Pixel(Cell const & cell);
		Cell Radar_Pixel_To_Cell(Point2D const & point);
		void Plot_Radar_Background(void);
		void Radar_Track(TechnoClass * techno, Point2D point);
		void Radar_Untrack(TechnoClass * techno, Point2D point);
		void Init_Radar(void);
		void Reset_Radar(void);
		void Clear_Radar(void);
		void Plot_Radar_Pixel(Point2D const & point);
		void Render_Tracked_Objects(void);
		void Radar_Pixel(Point2D const & point);

		void Compute_Foundations(void);
		FOUNDATION_LIST const & Get_Foundation(BuildingTypeClass * btype);

		void Radar_Cell(Cell const & cell);
		void Resolve_Radar_Point(Point2D const & point, Cell & cell, ObjectClass *& object);
		void Set_Radar_State(bool on);

		void Toggle_Radar(bool on);
		bool Is_Playing_Movie(void);
		void Redraw_Radar(bool complete);

		void Render_Radar(void);
		void Play_Movie(void);
		void Show_Movie_Frame(VQHandle const * handle);
		void Complete_Radar_Refresh(void);

		// Plays the last part of the radar animation, even if no movie follows.
		void Queue_Next_Movie(void) {RadarState = RSTATE_NEXT_MOVIE; RadarAnimFrame = RADAR_ACTIVATED_FRAME;}

		void Clear_Background_Stack(void) { BackgroundStack.Clear(); }

		void Set_Radar_Scale(int scale) { RadarScale = scale; }

	public:

		/*
		**	Radar map constant values.
		*/
		enum RadarClassEnums {
			RADAR_ACTIVATED_FRAME = 25,
			MAX_RADAR_FRAMES = 40
		};

		// The part of SidebarSurface that changed in this frame.
		Rect LastDrawRect;

		DSurface * RadarSurface;

	protected:

		// The ground without units and buildings. RadarSurface is the finished radar map.
		BSurface * BackgroundSurface;

		// Cells whose ground has changed.
		DynamicVectorClass<Cell> BackgroundStack;

		// Two columns for each cell and one row for each diagonal of cells, before the map is
		// scaled to its size in pixels. See Cell_Radar_Rect.
		RGBClass * BackgroundColors;

		/*
		**	This gadget class is used for capturing input to the tactical map. All mouse input
		**	will be routed through this gadget.
		*/
		class RTacticalClass : public GadgetClass {
			public:
				RTacticalClass(void) : GadgetClass(0,0,0,0,LEFTPRESS|LEFTRELEASE|LEFTHELD|LEFTUP|RIGHTPRESS|RIGHTUP,true) {};

			protected:
				virtual int Action(unsigned flags, KeyNumType & key) override;
			friend class RadarClass;
		};
		friend class RTacticalClass;

		/*
		**	This is the "button" that tracks all input to the tactical map.
		**	It must be available to derived classes, for Save/Load purposes.
		*/
		static RTacticalClass RadarButton;

	private:

		/*
		**	The width and height is controlled by the actual dimensions
		**	of the radar map display box (in pixels).
		*/
		int RadarCellWidth;
		int RadarCellHeight;
		// The part of BackgroundSurface that changed.
		Rect CellRedrawRect;

		RadarTrackingClass RadarTracking;

		/*
		**	This is the list of radar pixels that need to be updated. Only a partial
		**	list is maintained for maximum speed.
		*/
		DynamicVectorClass<Point2D> PixelStack;
		// One bit per pixel, set if it is already in PixelStack.
		unsigned char * PixelFlags;

		// The pixels of buildings of each size, relative to their RadarPos.
		FOUNDATION_LIST Foundation[BSIZE_COUNT];

		/*
		**	This is the zoom factor to use. This value is the number of pixels wide
		**	each cell will occupy on the radar map. Completely zoomed out would be a
		**	value of 1.
		*/
		float ZoomFactor;

		/*
		**	The current radar position as the upper left corner cell for the
		**	radar map display.
		*/
		int RadarScale;
		int RadarX;

		int RadarY;

		/*
		**	This is the origin (pixel offsets) for the upper left corner
		**	of the radar map within the full radar map area of the screen.
		**	This is biased so that the radar map, when smaller than full
		**	size will appear centered.
		*/
		Rect RadarRect;

		enum RadarStateType {
			RSTATE_INACTIVE,
			RSTATE_ACTIVE,
			RSTATE_DEACTIVATING,
			RSTATE_ACTIVATING,
			RSTATE_NEXT_MOVIE,
			RSTATE_MOVIE_DONE,
		};

		int RadarState;

		enum RadarModeType {
			RMODE_UNAVAILABLE,
			RMODE_TACTICAL,
			RMODE_PLAYER_NAMES,	// Only in old saves.
			RMODE_MOVIE,
			RMODE_4,
			RMODE_5,
		};

		int RadarMode;

		// The mode after the movie.
		int SuspendedRadarMode;

		/*
		**	If the radar map is visible then this flag is true.
		*/
		bool DoesRadarExist;

		/*
		**	If the radar map must be completely redrawn, then this flag will be true.
		**	Typical causes of this would be when the radar first appears, or when the
		**	screen has been damaged.
		*/
		bool IsToRedraw;
		bool FullRedraw;

		// The white rectangle around the visible part of the map.
		Rect RadarViewRect;

		Rect OldRadarViewRect;

		int RadarAnimFrame;

		CDTimerClass<SystemTimerClass> RadarAnimTimer;

		static void const * RadarAnim;
};
