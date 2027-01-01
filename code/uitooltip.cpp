/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "uitooltip.h"

#include "_map.h"
#include "_ui.h"
#include "_xmouse.h"
#include "ui/screens/gametip/uigametip.h"
#include "ui/uishell.h"
#include "ui/uiview.h"
#include "video.h"
#include "vidscale.h"


static const int UI_TOOLTIP_BELOW_POINTER = 16;


UIToolTip::UIToolTip(void) :
	BASECLASS(),
	OpenFailed(false),
	Drawn(false)
{
}


UIToolTip::~UIToolTip()
{
	Close();
}


bool UIToolTip::Update(ToolTipText *)
{
	// A panel in front of the map or the sidebar has tooltips of its own.
	if (Get_Mouse_State() < 0 || UIShell.Owns_Pointer()) {
		return(false);
	}

	return(Open());
}


void UIToolTip::Reset(const ToolTipText * text)
{
	Take_Down();
	BASECLASS::Reset(text);
}


void UIToolTip::Draw_Current(bool sidebar)
{
	if (sidebar) {
		return;
	}

	Drawn = false;
	BASECLASS::Draw_Current(true);
	if (!Drawn) {
		Take_Down();
	}
}


void UIToolTip::Draw(const ToolTipText * text)
{
	Drawn = true;
	if (Presenter == nullptr || View == nullptr) {
		return;
	}

	VideoScaleInfo const & scale = Video_Get_Scale_Info();
	// Converts game pixels to window pixels, counted from the corner of the game's picture.
	auto overlay = [&scale](int x, int y) {
		Point2D point(x, y);
		Game_Point_To_Window(point);
		return(Point2D(point.X - scale.DestX, point.Y - scale.DestY));
	};

	Point2D const pointer = overlay(text->Pos.X, text->Pos.Y);
	Point2D const below = overlay(0, UI_TOOLTIP_BELOW_POINTER);
	Point2D const origin = overlay(0, 0);

	UIGameTipPlacement & placement = Presenter->Placement;
	placement.PointerX = (float)pointer.X;
	placement.PointerY = (float)pointer.Y;
	placement.Below = (float)(below.Y - origin.Y);

	Rect const & region = Current_Tool_Tip()->Region;
	Point2D const topleft = overlay(region.X, region.Y);
	Point2D const bottomright = overlay(region.X + region.Width, region.Y + region.Height);
	placement.Beside = !Current_Tool_Tip()->TracksPointer;
	if (placement.Beside) {
		placement.ControlLeft = (float)topleft.X;
		placement.ControlTop = (float)topleft.Y;
		placement.ControlRight = (float)bottomright.X;
		placement.ControlBottom = (float)bottomright.Y;
		placement.Upright = region.Height > region.Width;
		placement.Left = 0.0f;
		placement.Top = 0.0f;
		placement.Right = (float)scale.DestWidth;
		placement.Bottom = (float)scale.DestHeight;
	} else {
		placement.Left = (float)topleft.X;
		placement.Top = (float)topleft.Y;
		placement.Right = (float)bottomright.X;
		placement.Bottom = (float)bottomright.Y;
	}

	Presenter->Text = text->Text;
	Presenter->Wanted = true;
	View->Sync();
}


const char * UIToolTip::ToolTip_Text(int id)
{
	if (Get_Mouse_State() < 0) {
		return(NULL);
	}
	return(Map.Help_Text(id));
}


bool UIToolTip::Open(void)
{
	std::string const sheet = UIShell.Side_Sheet();
	if (View != nullptr && sheet == Sheet) {
		return(true);
	}

	Close();
	// Don't try again for every tooltip.
	if (OpenFailed) {
		return(false);
	}

	Presenter = std::make_unique<UIGameTipPresenterClass>();
	View = UI_Game_Tip_View(*Presenter);
	if (!UIShell.Show_Modeless(*View)) {
		View.reset();
		Presenter.reset();
		OpenFailed = true;
		return(false);
	}

	Sheet = sheet;
	return(true);
}


void UIToolTip::Close(void)
{
	if (View != nullptr) {
		UIShell.Hide_Modeless(*View);
		View.reset();
		Presenter.reset();
	}
}


void UIToolTip::Take_Down(void)
{
	if (Presenter != nullptr && Presenter->Wanted) {
		Presenter->Wanted = false;
		View->Sync();
		Video_Mark_Overlay_Dirty();
	}
}
