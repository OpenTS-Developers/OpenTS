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

#include "index.h"
#include "point.h"
#include "rect.h"
#include "vector.h"

#include <string>

struct WindowEvent;

class ToolTip
{
public:
	ToolTip(void) : ID(0), Region(0, 0, 0, 0), Text(0), TracksPointer(false) {}
	~ToolTip(void){}
	ToolTip(ToolTip const &that) : ID(that.ID), Region(that.Region), Text(that.Text), TracksPointer(that.TracksPointer) {}

	unsigned ID;

	Rect Region;

	int Text;	// String ID, or 0 to get the text from ToolTip_Text.

	bool TracksPointer;	// Show it at the mouse instead of beside Region.
};


struct ToolTipText
{
	Point2D Pos;
	int TextWidth;
	int TextHeight;
	std::string Text;
};

class ToolTipManager
{
	public:
		ToolTipManager(void);
		virtual ~ToolTipManager(void);

		void Activate(bool state);

		void Handle_Window_Event(WindowEvent const & event);
		void Service(void);

		int Get_Timer_Delay(void);
		void Set_Timer_Delay(int delay);

		int Get_Lifetime(void);
		void Set_Lifetime(int lifetime);

		int Get_Count(void);

		bool Add(ToolTip const * tooltip);
		void Remove(unsigned id);

		bool Find(unsigned id, ToolTip * tooltip);

		ToolTip const * Find_From_Pos(Point2D &pt);

		virtual bool Update(ToolTipText *text);
		virtual void Reset(ToolTipText const *text);

		bool Process(void);

		virtual void Draw_Current(bool refresh = false);
		virtual void Draw(const ToolTipText *text);
		virtual const char *ToolTip_Text(int id);

		void Reset_Current(void);

		enum {
			TOOLTIP_DELAY = 1000,		// 1 second
			TOOLTIP_LIFETIME = 10000,	// 10 seconds
			TOOLTIP_RESHOW = 1000,		// The next tooltip appears at once within this time (ms).
		};

	protected:
		ToolTip const * Current_Tool_Tip(void) const { return(CurrentToolTip); }

	private:
		void Start_Timer(int delay);
		void Follow_Pointer(int x, int y);

		bool WasShown;
		unsigned long HiddenAt;

		bool IsDismissed;
		unsigned DismissedID;

		bool TimerRunning;
		unsigned long TimerDue;

		bool IsActive;

		Point2D LastMousePos;

		ToolTip const * CurrentToolTip;

		ToolTipText CurrentToolTipInfo;

		int ToolTipDelay;

		int ToolTipLifetime;

		DynamicVectorClass<ToolTip const *> ToolTips;

		IndexClass<unsigned, ToolTip const *> ToolTipIndex;
};
