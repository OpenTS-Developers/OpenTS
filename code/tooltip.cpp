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

#include "tooltip.h"

#include "data.h"
#include "dbgprint.h"
#include "sdl/sdlwindow.h"
#include "vidscale.h"
#include "windowevent.hh"


ToolTipManager::ToolTipManager(void) :
	TimerRunning(false),
	TimerDue(0),
	WasShown(false),
	HiddenAt(0),
	IsDismissed(false),
	DismissedID(0),
	IsActive(false),
	CurrentToolTip(NULL),
	ToolTipDelay(TOOLTIP_DELAY),
	ToolTipLifetime(TOOLTIP_LIFETIME)
{
	ToolTips.Clear();
	ToolTipIndex.Clear();
}


ToolTipManager::~ToolTipManager(void)
{
	Reset_Current();

	ToolTipIndex.Clear();

	for (int i = 0; i < ToolTips.Count(); i++) {
		ToolTip * ptr = (ToolTip *)ToolTips[i];
		if (ptr != NULL) {
			delete ptr;
		}
	}

	ToolTips.Clear();
}


void ToolTipManager::Activate(bool state)
{
	if (IsActive != state) {
		IsActive = state;
		if (!IsActive) {
			TimerRunning = false;
			Reset_Current();
			WasShown = false;
			IsDismissed = false;
		}

		DebugString("Tooltips are %s.\n", IsActive == true ? "on" : "off");
	}
}


void ToolTipManager::Handle_Window_Event(WindowEvent const & event)
{
	if (IsActive != true) {
		return;
	}

	switch (event.Type) {
		case WINDOW_EVENT_MOUSE_DOWN:
		case WINDOW_EVENT_MOUSE_UP:
			if (event.Button <= WINDOW_BUTTON_MIDDLE && event.Clicks == 1) {
				Point2D point(event.X, event.Y);
				Window_Point_To_Game(point);
				ToolTip const * under = Find_From_Pos(point);
				if (under != NULL && !under->TracksPointer) {
					// Don't show this tooltip again until the mouse has left its region.
					IsDismissed = true;
					DismissedID = under->ID;
				}
				TimerRunning = false;
				Reset_Current();
			}
			break;

		case WINDOW_EVENT_MOUSE_MOVE:
			Follow_Pointer(event.X, event.Y);
			break;

		default:
			break;
	}
}


void ToolTipManager::Follow_Pointer(int x, int y)
{
	Point2D point(x, y);
	Window_Point_To_Game(point);
	ToolTip const * under = Find_From_Pos(point);

	if (IsDismissed && (under == NULL || under->ID != DismissedID)) {
		IsDismissed = false;
	}

	if (under != NULL && under == CurrentToolTip && !under->TracksPointer) {
		return;
	}

	bool const warm = CurrentToolTip != NULL || (WasShown && timeGetTime() - HiddenAt <= (unsigned long)TOOLTIP_RESHOW);
	Reset_Current();

	bool const now = warm && under != NULL && !under->TracksPointer && !IsDismissed;
	Start_Timer(now ? 0 : ToolTipDelay);
}


/// <summary>
/// Call this regularly. Tooltips only appear and expire here.
/// </summary>
void ToolTipManager::Service(void)
{
	if (IsActive != true || !TimerRunning || (long)(timeGetTime() - TimerDue) < 0) {
		return;
	}

	TimerRunning = false;
	if (CurrentToolTip != NULL) {
		if (!CurrentToolTip->TracksPointer) {
			IsDismissed = true;
			DismissedID = CurrentToolTip->ID;
		}
		Reset_Current();
	} else {
		int x = 0;
		int y = 0;
		Main_Window_Cursor_Position(x, y);
		LastMousePos.X = x;
		LastMousePos.Y = y;
		Window_Point_To_Game(LastMousePos);
		CurrentToolTip = Find_From_Pos(LastMousePos);
		if (CurrentToolTip != NULL && IsDismissed && CurrentToolTip->ID == DismissedID) {
			CurrentToolTip = NULL;
		}
		if (Process() == true) {
			Start_Timer(ToolTipLifetime);
		}
	}
}


void ToolTipManager::Start_Timer(int delay)
{
	TimerRunning = true;
	TimerDue = timeGetTime() + (unsigned long)delay;
}


int ToolTipManager::Get_Timer_Delay(void)
{
	return(ToolTipDelay);
}


void ToolTipManager::Set_Timer_Delay(int delay)
{
	ToolTipDelay = delay;
}


int ToolTipManager::Get_Lifetime(void)
{
	return(ToolTipLifetime);
}


void ToolTipManager::Set_Lifetime(int lifetime)
{
	ToolTipLifetime = lifetime;
}


int ToolTipManager::Get_Count(void)
{
	return(ToolTips.Count());
}


/// <summary>
/// Stores a copy. Returns false if there is already a tooltip with this ID.
/// </summary>
bool ToolTipManager::Add(ToolTip const * tooltip)
{
	if (!Find(tooltip->ID, NULL)) {
		ToolTip * tt = new ToolTip(*tooltip);
		if (tt != NULL) {
			if (ToolTips.Add(tt)) {
				ToolTipIndex.Add_Index(tt->ID, tt);
				return(true);
			}
			delete tt;
		}
	}
	return(false);
}


void ToolTipManager::Remove(unsigned id)
{
	if (ToolTipIndex.Is_Present(id)) {
		ToolTip * tooltip = (ToolTip *)ToolTipIndex[id];

		if (CurrentToolTip == tooltip) {
			Reset_Current();
		}

		ToolTipIndex.Remove_Index(tooltip->ID);
		ToolTips.Delete(tooltip);

		if (tooltip != NULL) {
			delete tooltip;
		}
	}
}


bool ToolTipManager::Find(unsigned id, ToolTip * tooltip)
{
	if (!ToolTipIndex.Is_Present(id)) {
		return(false);
	}

	if (tooltip != NULL) {
		*tooltip = *ToolTipIndex[id];
	}

	return(true);
}


ToolTip const * ToolTipManager::Find_From_Pos(Point2D &xy)
{
	for (int i = 0; i < ToolTips.Count(); i++) {
		Rect const & region = ToolTips[i]->Region;
		if (xy.X >= region.X &&
			xy.X <= region.X + region.Width &&
			xy.Y >= region.Y &&
			xy.Y <= region.Y + region.Height) {

			return(ToolTips[i]);
		}
	}
	return(NULL);
}


bool ToolTipManager::Update(ToolTipText *text)
{
	return(true);
}


void ToolTipManager::Reset(const ToolTipText *text)
{
	CurrentToolTipInfo.Pos.X = 0;
	CurrentToolTipInfo.Pos.Y = 0;
	CurrentToolTipInfo.TextWidth = 0;
	CurrentToolTipInfo.TextHeight = 0;
	CurrentToolTip = NULL;
}


bool ToolTipManager::Process(void)
{
	ToolTip const * cur = CurrentToolTip;
	if (cur != NULL) {
		const char *str = cur->Text == 0 ? ToolTip_Text(cur->ID) : Fetch_String(cur->Text);

		if (str != NULL && strlen(str) > 0) {

			CurrentToolTipInfo.Text = str;

			CurrentToolTipInfo.Pos.X = LastMousePos.X;
			CurrentToolTipInfo.Pos.Y = LastMousePos.Y;
			CurrentToolTipInfo.TextWidth = 0;
			CurrentToolTipInfo.TextHeight = 0;

			ToolTipText & txt = CurrentToolTipInfo;

			if (!Update(&CurrentToolTipInfo)) {
				txt.Pos.X = 0;
				txt.Pos.Y = 0;
				txt.TextWidth = 0;
				txt.TextHeight = 0;
				CurrentToolTip = NULL;
			}

		} else {
			CurrentToolTipInfo.Pos.X = 0;
			CurrentToolTipInfo.Pos.Y = 0;
			CurrentToolTipInfo.TextWidth = 0;
			CurrentToolTipInfo.TextHeight = 0;
			CurrentToolTip = NULL;
		}
	}

	return(CurrentToolTip != NULL);
}


void ToolTipManager::Draw_Current(bool refresh)
{
	if (refresh == true) {
		Process();
	}

	if (CurrentToolTip != NULL) {
		Draw(&CurrentToolTipInfo);
	}
}


void ToolTipManager::Draw(const ToolTipText *text)
{
	DebugString("ToolTip: %s\n", text->Text.c_str());
}


const char *ToolTipManager::ToolTip_Text(int id)
{
	return(NULL);
}


void ToolTipManager::Reset_Current(void)
{
	if (CurrentToolTip != NULL) {
		WasShown = true;
		HiddenAt = timeGetTime();
		Reset(&CurrentToolTipInfo);
	}
}
