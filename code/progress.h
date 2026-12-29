/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "always.h"

#include "point.h"
#include "sun.h"
#include "ui/screens/waitbox/uiwaitbox.h"
#include "win.h"

class ShapeSet;

class ProgressScreenClass
{
	public:
		ProgressScreenClass(void);
		~ProgressScreenClass(void);

		void Initialize(double progress, int count, bool usedialog = false);
		void End(void);

		void Set_Progress_Percent(int index, double value, Point2D pt=Point2D(-1,-1));
		void Add_Progress_Percent(int index, double value, Point2D pt=Point2D(-1,-1));

		double Get_Current_Progress(int index) const
		{
			//if (index < 8) {
				return(PlayerProgress[index] / MainProgress);
			//}
			//return MainProgress;
		}
		double Get_Current_Progress(void) const;

		int Get_Bar_Width(void) const;

		void Set_Graphic_Data(const char * progbar, const char * background = NULL, const char * string = NULL, Point2D pt=Point2D(-1,-1));
		void Display_Progress(Point2D pt = Point2D(-1,-1));

		void Begin_Dialog(void);
		void End_Dialog(void);
	private:
		void Advance_Milestone(int index, Point2D pt);

	public:
		double PlayerProgress[MAX_PLAYERS];	// 0 to MainProgress.

		double MainProgress;	// The value that means 100%.

		const char * String;

		ShapeSet * Shape;

		const char * Background;

		bool IsActive;

		char PlayerCount;

		UIWaitBoxClass Box;

		Point2D Pos;	// The center of the first bar.

		int Percentage;	// The last message that was reached.

		// Indexes of the messages. -1 is none.
		int Reached;
		int Printed;
};

extern ProgressScreenClass Progress;
