/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "sdl/sdlwindow.h"

#include "dbgprint.h"
#include "gamewindow.h"
#include "resource.h"
#include "sdl/sdlevents.h"
#include "sdl/sdlinput.h"
#include "sdl/sdlkeys.h"
#include "win.h"

#include <commctrl.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <vector>


namespace
{
bool _Started = false;
SDL_Window * _Window = nullptr;
int _NativeModals = 0;		// Number of open message boxes.
bool _Watching = false;		// Watch_Window is running.
bool _Unattended = false;	// Nobody is there to see a window.

SDLInputStateClass _Input;

SDL_Cursor * _SystemCursors[UI_CURSOR_COUNT];

// The numbers of our own SDL events. 0 if SDL had none left.
Uint32 _CaptureCancelled = 0;
Uint32 _ModalLoopEnded = 0;
UINT_PTR const WindowSubclass = 2;


void Set_Hint(char const * name, char const * value)
{
	if (!SDL_SetHint(name, value)) {
		DebugString("SDL: hint %s was not set: %s\n", name, SDL_GetError());
	}
}


void Set_Hint(char const * name, int value)
{
	char text[16];
	std::snprintf(text, sizeof(text), "%d", value);
	Set_Hint(name, text);
}


// Some of these are the defaults of SDL. We set them anyway, in case a new version changes them.
void Set_Hints(void)
{
	Set_Hint(SDL_HINT_QUIT_ON_LAST_WINDOW_CLOSE, "0");
	Set_Hint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");
	Set_Hint(SDL_HINT_WINDOWS_CLOSE_ON_ALT_F4, "1");
	Set_Hint(SDL_HINT_WINDOWS_ENABLE_MENU_MNEMONICS, "0");
	Set_Hint(SDL_HINT_WINDOWS_RAW_KEYBOARD, "0");
	Set_Hint(SDL_HINT_WINDOWS_GAMEINPUT, "0");
	Set_Hint(SDL_HINT_WINDOWS_ERASE_BACKGROUND_MODE, "0");
	Set_Hint(SDL_HINT_WINDOWS_INTRESOURCE_ICON, IDI_SUN);
	Set_Hint(SDL_HINT_WINDOWS_INTRESOURCE_ICON_SMALL, IDI_SUN);
	Set_Hint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS, "0");
	Set_Hint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1");
	Set_Hint(SDL_HINT_WINDOW_ALLOW_TOPMOST, "0");
	Set_Hint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, "1");
	Set_Hint(SDL_HINT_MOUSE_AUTO_CAPTURE, "1");
	Set_Hint(SDL_HINT_MOUSE_EMULATE_WARP_WITH_RELATIVE, "0");
	Set_Hint(SDL_HINT_MOUSE_DOUBLE_CLICK_TIME, (int)GetDoubleClickTime());
	Set_Hint(SDL_HINT_MOUSE_DOUBLE_CLICK_RADIUS, GetSystemMetrics(SM_CXDOUBLECLK) / 2);
	Set_Hint(SDL_HINT_KEYCODE_OPTIONS, "french_numbers,latin_letters");
}


void Set_Window_Icon(MainWindowIcon const & icon)
{
	if (icon.Width <= 0 || icon.Height <= 0 || icon.Width > std::numeric_limits<int>::max() / 4) {
		return;
	}

	size_t const pitch = (size_t)icon.Width * 4;
	if ((size_t)icon.Height > icon.Pixels.size() / pitch) {
		return;
	}

	SDL_Surface * surface = SDL_CreateSurfaceFrom(icon.Width, icon.Height, SDL_PIXELFORMAT_RGBA32,
		(void *)icon.Pixels.data(), (int)pitch);
	if (surface == nullptr) {
		DebugString("SDL: the window icon surface was not created: %s\n", SDL_GetError());
		return;
	}
	if (!SDL_SetWindowIcon(_Window, surface)) {
		DebugString("SDL: the window icon was not set: %s\n", SDL_GetError());
	}
	SDL_DestroySurface(surface);
}


// Pixels per SDL unit. This is always 1 on Windows.
float Pixel_Density(void)
{
	float density = (_Window != nullptr) ? SDL_GetWindowPixelDensity(_Window) : 1.0f;
	return(density > 0.0f ? density : 1.0f);
}


void Dispatch(WindowEvent const & event)
{
	if (event.Type == WINDOW_EVENT_FOCUS_GAINED) {
		_Input.Focus_Gained();
	} else if (event.Type == WINDOW_EVENT_FOCUS_LOST) {
		_Input.Focus_Lost();
	}

	if (event.Type == WINDOW_EVENT_FOCUS_GAINED) {
		SDL_DisableScreenSaver();
	} else if (event.Type == WINDOW_EVENT_FOCUS_LOST) {
		SDL_EnableScreenSaver();
	}

	Game_Window_Handle_Event(event);
}


HWND Window_Handle(void)
{
	if (_Window == nullptr) {
		return(NULL);
	}
	return((HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(_Window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
}


void Post_Event(Uint32 type)
{
	if (type != 0) {
		SDL_Event event;
		SDL_zero(event);
		event.type = type;
		SDL_PushEvent(&event);
	}
}


// SDL has no events for these messages, so we add our own.
LRESULT CALLBACK Watch_Messages(HWND window, UINT message, WPARAM wparam, LPARAM lparam, UINT_PTR, DWORD_PTR)
{
	if (message == WM_CANCELMODE || (message == WM_CAPTURECHANGED && lparam != 0 && (HWND)lparam != window)) {
		Post_Event(_CaptureCancelled);
	}

	LRESULT const result = DefSubclassProc(window, message, wparam, lparam);
	// The player has finished moving the window or closed its menu.
	if (message == WM_EXITSIZEMOVE || message == WM_EXITMENULOOP) {
		Post_Event(_ModalLoopEnded);
	}
	return(result);
}


void Handle_SDL_Event(SDL_Event const & sdlevent)
{
	if (_CaptureCancelled != 0 && sdlevent.type == _CaptureCancelled) {
		WindowEvent event;
		event.Type = WINDOW_EVENT_CAPTURE_LOST;
		Dispatch(event);
		return;
	}

	_Input.Drop_Released_Keys();

	if (_ModalLoopEnded != 0 && sdlevent.type == _ModalLoopEnded) {
		// SDL released all keys when the loop started. Ask Windows which ones are still down.
		if (_Window != nullptr && (SDL_GetWindowFlags(_Window) & SDL_WINDOW_INPUT_FOCUS) != 0) {
			_Input.Hold_Windows_Keys();
		}
		return;
	}

	if (sdlevent.type == SDL_EVENT_QUIT) {
		DebugString("SDL: the system asked the game to quit\n");
	}

	int const before = _Input.Modifiers();
	bool continued = false;
	if (sdlevent.type == SDL_EVENT_KEY_DOWN || sdlevent.type == SDL_EVENT_KEY_UP) {
		continued = _Input.Track_Key(sdlevent.key);
	}

	std::vector<WindowEvent> events;
	Window_Events_From_SDL(sdlevent, Pixel_Density(), _Input.Modifiers(), events);
	for (WindowEvent & event : events) {
		if (event.Type == WINDOW_EVENT_KEY_DOWN && continued) {
			event.Repeat = true;
		}

		// If Alt itself is released, its modifier is already gone. It still is a system key.
		if (event.Type == WINDOW_EVENT_KEY_UP && (before & WINDOW_MOD_ALT) != 0 && (before & WINDOW_MOD_CTRL) == 0) {
			event.System = true;
		}
		Dispatch(event);
	}
}


// Events that Watch_Window handles, so Main_Window_Pump_Events leaves them out.
bool Watched(Uint32 type)
{
	return(type == SDL_EVENT_WINDOW_EXPOSED || type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED);
}


// While the player moves or resizes the window, SDL_PollEvent doesn't return. SDL still calls this,
// so the game can redraw.
bool SDLCALL Watch_Window(void *, SDL_Event * sdlevent)
{
	if (!Watched(sdlevent->type) || _Watching) {
		return(true);
	}

	_Watching = true;
	Handle_SDL_Event(*sdlevent);
	_Watching = false;
	return(true);
}


bool SDLCALL Watch_Keys(void *, SDL_Event * sdlevent)
{
	if (sdlevent->type == SDL_EVENT_KEY_DOWN) {
		_Input.Note_Queued_Key(sdlevent->key);
	}
	return(true);
}


SDL_SystemCursor System_Cursor_Of(UICursor shape)
{
	switch (shape) {
		case UI_CURSOR_TEXT:		return(SDL_SYSTEM_CURSOR_TEXT);
		case UI_CURSOR_HAND:		return(SDL_SYSTEM_CURSOR_POINTER);
		case UI_CURSOR_RESIZE_NS:	return(SDL_SYSTEM_CURSOR_NS_RESIZE);
		case UI_CURSOR_RESIZE_EW:	return(SDL_SYSTEM_CURSOR_EW_RESIZE);
		case UI_CURSOR_RESIZE_NESW:	return(SDL_SYSTEM_CURSOR_NESW_RESIZE);
		case UI_CURSOR_RESIZE_NWSE:	return(SDL_SYSTEM_CURSOR_NWSE_RESIZE);
		case UI_CURSOR_MOVE:		return(SDL_SYSTEM_CURSOR_MOVE);
		case UI_CURSOR_UNAVAILABLE:	return(SDL_SYSTEM_CURSOR_NOT_ALLOWED);
		default:					return(SDL_SYSTEM_CURSOR_DEFAULT);
	}
}


bool Start_SDL(void)
{
	if (_Started) {
		return(true);
	}

	Set_Hints();

	if (!SDL_RegisterApp("Tiberian Sun", 0, ProgramInstance)) {
		DebugString("SDL: the window class was not registered: %s\n", SDL_GetError());
	}
	SDL_SetMainReady();

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		DebugString("SDL: video did not start: %s\n", SDL_GetError());
		SDL_UnregisterApp();
		return(false);
	}

	Uint32 const events = SDL_RegisterEvents(2);
	if (events != 0) {
		_CaptureCancelled = events;
		_ModalLoopEnded = events + 1;
	}
	_Started = true;
	return(true);
}


void Begin_Native_Modal(void)
{
	_NativeModals++;
}


void End_Native_Modal(void)
{
	if (_NativeModals == 0 || --_NativeModals != 0 || _Window == nullptr) {
		return;
	}

	// The box had the focus for a while. Drop these events and send one with the current state.
	SDL_PumpEvents();
	SDL_FlushEvent(SDL_EVENT_WINDOW_FOCUS_LOST);
	SDL_FlushEvent(SDL_EVENT_WINDOW_FOCUS_GAINED);

	WindowEvent focus;
	focus.Type = ((SDL_GetWindowFlags(_Window) & SDL_WINDOW_INPUT_FOCUS) != 0) ? WINDOW_EVENT_FOCUS_GAINED : WINDOW_EVENT_FOCUS_LOST;
	Dispatch(focus);
}


}


/// <summary>
/// Stops SDL too. Destroy the renderer first.
/// </summary>
void Main_Window_Destroy(void)
{
	if (!_Started) {
		return;
	}

	for (SDL_Cursor * & cursor : _SystemCursors) {
		if (cursor != nullptr) {
			SDL_DestroyCursor(cursor);
			cursor = nullptr;
		}
	}

	if (_Window != nullptr) {
		SDL_RemoveEventWatch(Watch_Window, nullptr);
		SDL_RemoveEventWatch(Watch_Keys, nullptr);
		RemoveWindowSubclass(Window_Handle(), Watch_Messages, WindowSubclass);
		SDL_DestroyWindow(_Window);
		_Window = nullptr;
	}

	SDL_Quit();
	SDL_UnregisterApp();
	_Started = false;
}


/// <summary>
/// In windowed mode, width and height are the size in pixels without the border. Fullscreen always
/// uses the resolution of the desktop.
/// </summary>
bool Main_Window_Create(bool windowed, int width, int height, MainWindowIcon const * icon)
{
	if (!Start_SDL() || _Window != nullptr) {
		return(false);
	}

	SDL_WindowFlags flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
	flags |= windowed ? SDL_WINDOW_RESIZABLE : SDL_WINDOW_FULLSCREEN;

	_Window = SDL_CreateWindow("Tiberian Sun", width, height, flags);
	if (_Window == nullptr) {
		DebugString("SDL: the window was not created: %s\n", SDL_GetError());
		return(false);
	}

	if (icon != nullptr) {
		Set_Window_Icon(*icon);
	}

	if (windowed) {
		// Pixel_Density needs the window, so set the size again now. Then center it.
		float const density = Pixel_Density();
		int const clientwidth = (int)std::lround(width / density);
		int const clientheight = (int)std::lround(height / density);
		SDL_SetWindowSize(_Window, clientwidth, clientheight);

		int top = 0;
		int left = 0;
		int bottom = 0;
		int right = 0;
		SDL_GetWindowBordersSize(_Window, &top, &left, &bottom, &right);

		SDL_Rect display;
		if (SDL_GetDisplayBounds(SDL_GetPrimaryDisplay(), &display)) {
			int const outerwidth = clientwidth + left + right;
			int const outerheight = clientheight + top + bottom;
			int const x = display.x + SDL_max((display.w - outerwidth) / 2, 0) + left;
			int const y = display.y + SDL_max((display.h - outerheight) / 2, 0) + top;
			SDL_SetWindowPosition(_Window, x, y);
		}
	}

	SDL_AddEventWatch(Watch_Window, nullptr);
	SDL_AddEventWatch(Watch_Keys, nullptr);
	SetWindowSubclass(Window_Handle(), Watch_Messages, WindowSubclass, 0);
	_Input.Reset();

	if (!_Unattended) {
		SDL_ShowWindow(_Window);
		SDL_RaiseWindow(_Window);
	}

	// Otherwise SDL sends no text events.
	SDL_StartTextInput(_Window);

	return(true);
}


NativeWindow Main_Window_Native(void)
{
	NativeWindow window = { NATIVE_WINDOW_DEFAULT, nullptr, nullptr };
	if (_Window != nullptr) {
		window.Handle = SDL_GetPointerProperty(SDL_GetWindowProperties(_Window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
	}
	return(window);
}


bool Main_Window_Drawable_Size(int & width, int & height)
{
	if (_Window == nullptr || !SDL_GetWindowSizeInPixels(_Window, &width, &height)) {
		return(false);
	}
	return(width > 0 && height > 0);
}


bool Main_Window_Minimized(void)
{
	return(_Window != nullptr && (SDL_GetWindowFlags(_Window) & SDL_WINDOW_MINIMIZED) != 0);
}


/// <summary>
/// The position on the screen, in pixels and without the border.
/// </summary>
bool Main_Window_Client_Rect(int & x, int & y, int & width, int & height)
{
	if (_Window == nullptr || !SDL_GetWindowPosition(_Window, &x, &y)) {
		return(false);
	}

	float const density = Pixel_Density();
	x = (int)std::floor((float)x * density);
	y = (int)std::floor((float)y * density);
	return(Main_Window_Drawable_Size(width, height));
}


/// <summary>
/// The center of the window stays where it is, if there is enough room on the screen.
/// </summary>
void Main_Window_Resize(int width, int height)
{
	if (_Window == nullptr) {
		return;
	}

	float const density = Pixel_Density();
	int const newwidth = (int)std::lround(width / density);
	int const newheight = (int)std::lround(height / density);

	int x = 0;
	int y = 0;
	int oldwidth = 0;
	int oldheight = 0;
	SDL_GetWindowPosition(_Window, &x, &y);
	SDL_GetWindowSize(_Window, &oldwidth, &oldheight);
	x += (oldwidth - newwidth) / 2;
	y += (oldheight - newheight) / 2;

	int top = 0;
	int left = 0;
	int bottom = 0;
	int right = 0;
	SDL_GetWindowBordersSize(_Window, &top, &left, &bottom, &right);

	SDL_Rect usable;
	if (SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(_Window), &usable)) {
		// The last two lines are for the title bar, which has to stay on the screen in any case.
		if (x + newwidth + right > usable.x + usable.w) x = usable.x + usable.w - newwidth - right;
		if (y + newheight + bottom > usable.y + usable.h) y = usable.y + usable.h - newheight - bottom;
		if (x - left < usable.x) x = usable.x + left;
		if (y - top < usable.y) y = usable.y + top;
	}

	SDL_SetWindowSize(_Window, newwidth, newheight);
	SDL_SetWindowPosition(_Window, x, y);
}


/// <summary>
/// Returns 0 if it isn't known.
/// </summary>
int Main_Window_Refresh_Rate(void)
{
	if (_Window == nullptr) {
		return(0);
	}

	SDL_DisplayMode const * mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(_Window));
	return(mode != nullptr ? (int)std::lround(mode->refresh_rate) : 0);
}


/// <summary>
/// Returns an empty list before Main_Window_Create.
/// </summary>
std::vector<std::pair<int, int>> Main_Window_Fullscreen_Sizes(void)
{
	std::vector<std::pair<int, int>> sizes;
	if (!_Started) {
		return(sizes);
	}

	int count = 0;
	SDL_DisplayMode ** modes = SDL_GetFullscreenDisplayModes(SDL_GetPrimaryDisplay(), &count);
	if (modes == nullptr) {
		DebugString("SDL: the display modes were not listed: %s\n", SDL_GetError());
		return(sizes);
	}

	for (int index = 0; index < count; index++) {
		float const density = modes[index]->pixel_density > 0.0f ? modes[index]->pixel_density : 1.0f;
		sizes.emplace_back((int)std::lround(modes[index]->w * density), (int)std::lround(modes[index]->h * density));
	}
	SDL_free(modes);

	std::sort(sizes.begin(), sizes.end());
	sizes.erase(std::unique(sizes.begin(), sizes.end()), sizes.end());
	return(sizes);
}


void Main_Window_Pump_Events(void)
{
	if (_Window == nullptr) {
		return;
	}

	SDL_Event sdlevent;
	while (SDL_PollEvent(&sdlevent)) {
		if (!Watched(sdlevent.type)) {
			Handle_SDL_Event(sdlevent);
		}
	}
}


/// <summary>
/// The window isn't redrawn at once, but when WINDOW_EVENT_EXPOSED arrives.
/// </summary>
void Main_Window_Request_Repaint(void)
{
	HWND const window = Window_Handle();
	if (window != NULL) {
		InvalidateRect(window, NULL, FALSE);
	}
}


/// <summary>
/// Doesn't bring the game in front of other programs.
/// </summary>
void Main_Window_Take_Focus(void)
{
	HWND const window = Window_Handle();
	if (window != NULL) {
		SetFocus(window);
	}
}


void Main_Window_Capture_Mouse(bool capture)
{
	if (_Window == nullptr) {
		return;
	}
	SDL_CaptureMouse(capture);

	HWND const window = Window_Handle();
	// SDL does nothing if it has already captured the mouse, but another window can have taken it.
	if (capture && (SDL_GetWindowFlags(_Window) & SDL_WINDOW_MOUSE_CAPTURE) != 0 && GetCapture() != window) {
		SetCapture(window);
	}
}


bool Main_Window_Mouse_Captured(void)
{
	HWND const window = Window_Handle();
	return(window != NULL && GetCapture() == window);
}


void Main_Window_Confine_Cursor(bool confine)
{
	if (_Window != nullptr) {
		SDL_SetWindowMouseGrab(_Window, confine);
	}
}


/// <summary>
/// Relative to the window, in pixels. The cursor can be outside.
/// </summary>
bool Main_Window_Cursor_Position(int & x, int & y)
{
	if (_Window == nullptr) {
		return(false);
	}

	float globalx = 0.0f;
	float globaly = 0.0f;
	SDL_GetGlobalMouseState(&globalx, &globaly);

	int windowx = 0;
	int windowy = 0;
	SDL_GetWindowPosition(_Window, &windowx, &windowy);

	float const density = Pixel_Density();
	x = (int)std::floor((globalx - (float)windowx) * density);
	y = (int)std::floor((globaly - (float)windowy) * density);
	return(true);
}


void Main_Window_Warp_Cursor(int x, int y)
{
	if (_Window != nullptr) {
		float const density = Pixel_Density();
		SDL_WarpMouseInWindow(_Window, (float)x / density, (float)y / density);
	}
}


/// <summary>
/// Mouse buttons count even if they were pressed outside the window.
/// </summary>
bool Main_Window_Key_Down(int virtualkey)
{
	switch (virtualkey) {
		case VK_LBUTTON:	return((SDL_GetGlobalMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK) != 0);
		case VK_RBUTTON:	return((SDL_GetGlobalMouseState(nullptr, nullptr) & SDL_BUTTON_RMASK) != 0);
		case VK_MBUTTON:	return((SDL_GetGlobalMouseState(nullptr, nullptr) & SDL_BUTTON_MMASK) != 0);
		case VK_XBUTTON1:	return((SDL_GetGlobalMouseState(nullptr, nullptr) & SDL_BUTTON_X1MASK) != 0);
		case VK_XBUTTON2:	return((SDL_GetGlobalMouseState(nullptr, nullptr) & SDL_BUTTON_X2MASK) != 0);
		default:			break;
	}

	return(_Started && _Input.Key_Down(virtualkey));
}


bool Main_Window_Key_Toggled(int virtualkey)
{
	return(_Input.Key_Toggled(virtualkey));
}


std::string Main_Window_Key_Name(int virtualkey)
{
	return(Virtual_Key_Name(virtualkey));
}


/// <summary>
/// The pixels are ARGB.
/// </summary>
SDL_Cursor * Main_Window_Create_Cursor(unsigned int const * pixels, int width, int height, int hotx, int hoty)
{
	if (!_Started || pixels == nullptr || width <= 0 || height <= 0) {
		return(nullptr);
	}

	SDL_Surface * surface = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_ARGB8888, (void *)pixels, width * 4);
	if (surface == nullptr) {
		return(nullptr);
	}

	SDL_Cursor * cursor = SDL_CreateColorCursor(surface, hotx, hoty);
	SDL_DestroySurface(surface);
	return(cursor);
}


void Main_Window_Destroy_Cursor(SDL_Cursor * cursor)
{
	if (_Started && cursor != nullptr) {
		// Otherwise SDL shows the arrow of Windows instead of ours.
		if (SDL_GetCursor() == cursor) {
			SDL_SetCursor(Main_Window_System_Cursor(UI_CURSOR_ARROW));
		}
		SDL_DestroyCursor(cursor);
	}
}


/// <summary>
/// Pass null to hide the cursor.
/// </summary>
void Main_Window_Set_Cursor(SDL_Cursor * cursor)
{
	if (!_Started) {
		return;
	}

	if (cursor == nullptr) {
		SDL_HideCursor();
		return;
	}

	SDL_SetCursor(cursor);
	SDL_ShowCursor();
}


/// <summary>
/// Don't destroy this cursor.
/// </summary>
SDL_Cursor * Main_Window_System_Cursor(UICursor shape)
{
	if (!_Started || shape < 0 || shape >= UI_CURSOR_COUNT) {
		return(nullptr);
	}

	SDL_Cursor * & cursor = _SystemCursors[shape];
	if (cursor == nullptr) {
		cursor = SDL_CreateSystemCursor(System_Cursor_Of(shape));
	}
	return(cursor);
}


/// <summary>
/// Replaces the arrow of Windows. The cursor is destroyed automatically. Pass null to get the arrow
/// of Windows back.
/// </summary>
void Main_Window_Set_Arrow(SDL_Cursor * cursor)
{
	if (!_Started) {
		if (cursor != nullptr) {
			SDL_DestroyCursor(cursor);
		}
		return;
	}

	SDL_Cursor * & arrow = _SystemCursors[UI_CURSOR_ARROW];
	if (arrow == cursor) {
		return;
	}

	SDL_Cursor * const previous = arrow;
	arrow = cursor;
	if (previous != nullptr && SDL_GetCursor() == previous) {
		SDL_SetCursor(Main_Window_System_Cursor(UI_CURSOR_ARROW));
	}
	if (previous != nullptr) {
		SDL_DestroyCursor(previous);
	}
}


std::string Main_Window_Clipboard_Text(void)
{
	if (!_Started) {
		return(std::string());
	}

	char * text = SDL_GetClipboardText();
	std::string result = (text != nullptr) ? text : "";
	SDL_free(text);
	return(result);
}


void Main_Window_Set_Clipboard_Text(std::string const & text)
{
	if (_Started) {
		SDL_SetClipboardText(text.c_str());
	}
}


/// <summary>
/// Call this before Main_Window_Create. The window stays hidden, and message boxes are written to
/// the log and to stderr instead.
/// </summary>
void Main_Window_Set_Unattended(bool unattended)
{
	_Unattended = unattended;
}


static void Report_Unattended_Box(char const * title, char const * text)
{
	DebugString("SDL: %s: %s\n", title, text);
	std::fprintf(stderr, "%s\n", text);
	std::fflush(stderr);
}


void Main_Window_Error_Box(char const * title, char const * text)
{
	if (_Unattended) {
		Report_Unattended_Box(title, text);
		return;
	}

	Begin_Native_Modal();
	if (!SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, text, _Window)) {
		DebugString("SDL: the message box was not shown: %s\n", SDL_GetError());
	}
	End_Native_Modal();
}


/// <summary>
/// Returns true for yes, and if Windows can't show the box. Without a player to answer it, the
/// answer is no.
/// </summary>
bool Main_Window_Confirm_Box(char const * title, char const * text, char const * yes, char const * no)
{
	if (_Unattended) {
		Report_Unattended_Box(title, text);
		return(false);
	}

	SDL_MessageBoxButtonData const buttons[] = {
		{ SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, yes },
		{ SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, no },
	};

	SDL_MessageBoxData box;
	SDL_zero(box);
	box.flags = SDL_MESSAGEBOX_WARNING | SDL_MESSAGEBOX_BUTTONS_LEFT_TO_RIGHT;
	box.window = _Window;
	box.title = title;
	box.message = text;
	box.numbuttons = SDL_arraysize(buttons);
	box.buttons = buttons;

	Begin_Native_Modal();
	int button = -1;
	bool const shown = SDL_ShowMessageBox(&box, &button);
	if (!shown) {
		DebugString("SDL: the message box was not shown: %s\n", SDL_GetError());
	}
	End_Native_Modal();
	return(!shown || button == 1);
}
