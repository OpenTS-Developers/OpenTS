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

/* $Header: /CounterStrike/SCROLL.H 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : SCROLL.H                                                     *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 11/18/94                                                     *
 *                                                                                             *
 *                  Last Update : November 18, 1994 [JLB]                                      *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "tab.h"

struct WindowEvent;


class ScrollClass: public TabClass
{
		typedef TabClass BASECLASS;

		friend class RadarClass::RTacticalClass;

	private:
		static CDTimerClass<SystemTimerClass> Counter;

		/*
		**	Inertia control for scrolling
		*/
		int	Inertia;

		bool IsCoastScrollAllowed;

		// In pixels, relative to the tactical view.
		Point2D RightPressPoint;

		// The player is scrolling with the right mouse button.
		bool IsDragOperation;

		// The left or the right button was pressed over the tactical view.
		bool IsMouseDown;

	public:
		ScrollClass(void);

		virtual void Serialize(SaveStreamClass & stream) override;

		void Set_Scroll_Coasting_Allowed(bool coasting) { IsCoastScrollAllowed = coasting; }

		virtual void AI(KeyNumType &input, Point2D const & xy) override;
		virtual void Init_IO(void) override {/*Counter = 0;*/BASECLASS::Init_IO();};
		virtual bool Is_Scrolling(void) const override;
		virtual void Abort_Drag_Select(void) override;

		bool Resolve_Point(Point2D const & point, Cell & cell, Coord & coord, ObjectClass * & object, bool & fog, bool & shadow);

		ActionType What_Action(Cell const & cell, ObjectClass * object, bool check_fog);

		void Handle_Window_Event(WindowEvent const & event);

	protected:
		virtual void Mouse_Right_Press(Point2D const & point = Point2D()) override;
		virtual void Mouse_Right_Release(Point2D const & point = Point2D()) override;

		void Scroll_AI(void);

		void Scroll_Edge(Point2D const & point);
		void Scroll_Coast(Point2D const & point);
};
