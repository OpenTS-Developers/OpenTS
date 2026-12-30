/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "gamewindow.h"

#include "_keyboar.h"
#include "_map.h"
#include "_surface.h"
#include "_tooltip.h"
#include "_ui.h"
#include "_xmouse.h"
#include "dbgprint.h"
#include "globals.h"
#include "goptions.h"
#include "gscreen.h"
#include "init.h"
#include "misc.h"
#include "movies.h"
#include "queue.h"
#include "scenario.h"
#include "sdl/sdlwindow.h"
#include "session.h"
#include "ui/rml/rmltexture.h"
#include "ui/uishell.h"
#include "uitooltip.h"
#include "video.h"
#include "vidscale.h"
#include "windowevent.hh"
#include "winstub.h"
#include "wwmouse.h"

#include <commctrl.h>


static bool _HandlingMouseWheel = false;
// The interface has used the last key press, so the game must not get its character either.
static bool _InterfaceTookKey = false;


static bool Is_Mouse_Event(WindowEventType type)
{
	switch (type) {
		case WINDOW_EVENT_MOUSE_MOVE:
		case WINDOW_EVENT_MOUSE_DOWN:
		case WINDOW_EVENT_MOUSE_UP:
		case WINDOW_EVENT_MOUSE_WHEEL:
			return(true);

		default:
			return(false);
	}
}


static void Set_Game_Focus(bool focused)
{
	if (GameInFocus == focused) {
		return;
	}

	GameInFocus = focused;
	if (!GameInFocus) {
		Focus_Loss();
		DebugString("Focus lost\n");
	} else {
		Focus_Restore();
		DebugString("Focus gained\n");
	}
}


static void On_Paint(bool update_surface)
{
	if (update_surface) {
		if (MouseCursor != NULL && VisibleSurface != NULL && HiddenSurface != NULL && CompositeSurface != NULL) {
			if (ScenarioActive == true) {
				Map.Blit_Sidebar(true);
				Update_Visible_Surface(CompositeSurface);
			} else if (Movie_Is_Playing() == true) {
				Movie_Update_Visible_Surface();
			} else {
				Update_Visible_Surface(HiddenSurface);
			}
		}
	}
	Video_Present_If_Dirty();
}


static void On_Right_Mouse_Up(void)
{
	Map.Set_Scroll_Coasting_Allowed(false);
}


static void On_Mouse_Wheel(int delta)
{
	if (_HandlingMouseWheel || !TacticalActive || !ScenarioActive || Movie_Is_Playing() || (Scen != NULL && Scen->IsInputLocked)) {
		return;
	}

	_HandlingMouseWheel = true;
	Execute_Command(delta < 0 ? "SidebarDown" : "SidebarUp");
	_HandlingMouseWheel = false;
}


static bool Select_Cursor(void)
{
	return(UIShell.Handle_Set_Cursor() || (MouseCursor != NULL && ((WWMouseClass *)MouseCursor)->Show_Game_Pointer()));
}


static void Update_Cursor(void)
{
	if (Select_Cursor()) {
		return;
	}

	// Less than 0 means that the mouse pointer is hidden.
	bool const visible = (MouseCursor == NULL || MouseCursor->Get_Mouse_State() >= 0);
	Main_Window_Set_Cursor(visible ? Main_Window_System_Cursor(UI_CURSOR_ARROW) : NULL);
}


static bool Handle_Event(WindowEvent const & event)
{
	if (ToolTips != NULL) {
		ToolTips->Handle_Window_Event(event);
	}

	bool const taken = UIShell.Handle_Window_Event(event);

	if (event.Type == WINDOW_EVENT_KEY_DOWN) {
		_InterfaceTookKey = taken;
	} else if (event.Type == WINDOW_EVENT_KEY_UP) {
		_InterfaceTookKey = false;
	} else if (event.Type == WINDOW_EVENT_TEXT && _InterfaceTookKey) {
		return(true);
	}

	if (taken) {
		return(true);
	}

	// The map and the keyboard need game coordinates.
	WindowEvent frame = event;
	if (Is_Mouse_Event(event.Type) && Video_Scaling_Active()) {
		Point2D point(event.X, event.Y);
		Window_Point_To_Game(point);
		frame.X = point.X;
		frame.Y = point.Y;
	}

	Map.Handle_Window_Event(frame);

	switch (event.Type) {
		case WINDOW_EVENT_EXPOSED:
			On_Paint(GameInFocus == true || WindowedMode == true);
			break;

		case WINDOW_EVENT_RESIZED:
			Video_On_Resize(event.Width, event.Height);
			Video_Set_Refresh_Rate(Main_Window_Refresh_Rate());
			break;

		case WINDOW_EVENT_DISPLAY_CHANGED:
			Video_Set_Refresh_Rate(Main_Window_Refresh_Rate());
			break;

		case WINDOW_EVENT_FOCUS_GAINED:
		case WINDOW_EVENT_FOCUS_LOST:
			Set_Game_Focus(event.Type == WINDOW_EVENT_FOCUS_GAINED);
			return(false);

		case WINDOW_EVENT_MOUSE_UP:
			if (event.Button == WINDOW_BUTTON_RIGHT) {
				On_Right_Mouse_Up();
			}
			break;

		case WINDOW_EVENT_MOUSE_WHEEL:
			if (!event.Horizontal) {
				On_Mouse_Wheel(event.Wheel < 0.0f ? -1 : 1);
			}
			break;

		// Outside of a mission, the close button does nothing.
		case WINDOW_EVENT_CLOSE_REQUESTED:
			if (GameActive && PlayerPtr != NULL) {
				Queue_Exit();
			}
			break;

		default:
			break;
	}

	/*
	**	Pass this event through to the keyboard handler.
	*/
	if (Keyboard != NULL) {
		Keyboard->Handle_Window_Event(frame);
	}

	return(false);
}


void Game_Window_Handle_Event(WindowEvent const & event)
{
	Handle_Event(event);

	if (event.Type == WINDOW_EVENT_MOUSE_MOVE || event.Type == WINDOW_EVENT_FOCUS_GAINED) {
		Update_Cursor();
	}
}


/// <summary>
/// In windowed mode, the size from the settings is used if there is one.
/// </summary>
bool Game_Window_Open(int width, int height)
{
	InitCommonControls();

	int clientwidth = width;
	int clientheight = height;
	if (WindowedMode) {
		if (Options.WindowWidth > 0) {
			clientwidth = Options.WindowWidth;
		}
		if (Options.WindowHeight > 0) {
			clientheight = Options.WindowHeight;
		}
	}

	std::vector<unsigned char> pixels;
	int iconwidth = 0;
	int iconheight = 0;
	UIImageResult const loaded = UI_Load_Image("icon.png", pixels, iconwidth, iconheight, false);
	MainWindowIcon const icon = { pixels, iconwidth, iconheight };
	if (!Main_Window_Create(WindowedMode, clientwidth, clientheight, loaded == UI_IMAGE_LOADED ? &icon : nullptr)) {
		return(false);
	}

	MainWindow = (HWND)Main_Window_Native().Handle;

	ToolTips = new UIToolTip();
	ToolTips->Set_Timer_Delay(500);	// Milliseconds.

	Main_Window_Set_Cursor(Main_Window_System_Cursor(UI_CURSOR_ARROW));
	return(true);
}


/// <summary>
/// The game gets no more events after this. Close the window with Game_Window_Close.
/// </summary>
void Game_Window_Begin_Shutdown(void)
{
	if (ToolTips != NULL) {
		delete ToolTips;
		ToolTips = NULL;
	}
	MainWindow = NULL;
}


/// <summary>
/// Shut down the renderer first.
/// </summary>
void Game_Window_Close(void)
{
	Game_Window_Begin_Shutdown();
	Main_Window_Destroy();
}
