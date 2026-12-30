/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


enum WindowEventType
{
	WINDOW_EVENT_NONE,
	WINDOW_EVENT_MOUSE_MOVE,
	WINDOW_EVENT_MOUSE_DOWN,
	WINDOW_EVENT_MOUSE_UP,
	WINDOW_EVENT_MOUSE_WHEEL,
	WINDOW_EVENT_KEY_DOWN,
	WINDOW_EVENT_KEY_UP,
	WINDOW_EVENT_TEXT,
	WINDOW_EVENT_FOCUS_GAINED,
	WINDOW_EVENT_FOCUS_LOST,
	WINDOW_EVENT_CAPTURE_LOST,
	WINDOW_EVENT_EXPOSED,
	WINDOW_EVENT_RESIZED,
	WINDOW_EVENT_DISPLAY_CHANGED,
	WINDOW_EVENT_CLOSE_REQUESTED,
};


// The interface uses these as indexes, so keep the order.
enum WindowMouseButton
{
	WINDOW_BUTTON_LEFT,
	WINDOW_BUTTON_RIGHT,
	WINDOW_BUTTON_MIDDLE,
	WINDOW_BUTTON_X1,
	WINDOW_BUTTON_X2,
};


enum WindowKeyModifier
{
	WINDOW_MOD_SHIFT = 0x01,
	WINDOW_MOD_CTRL = 0x02,
	WINDOW_MOD_ALT = 0x04,
	WINDOW_MOD_CAPS = 0x08,
	WINDOW_MOD_NUM = 0x10,
};


struct WindowEvent
{
	WindowEventType Type = WINDOW_EVENT_NONE;

	// In pixels of the window, not of the game.
	int X = 0;
	int Y = 0;
	WindowMouseButton Button = WINDOW_BUTTON_LEFT;

	int Clicks = 1;	// 2 for the second click of a double-click.

	// In notches. Greater than 0 is up, or to the right if Horizontal is true.
	float Wheel = 0.0f;
	bool Horizontal = false;

	int VirtualKey = 0;	// A VK_ code of Windows.

	int Modifiers = 0;	// WindowKeyModifier flags.
	bool Repeat = false;

	// True for keys that are pressed together with Alt (but not AltGr), and for F10.
	bool System = false;

	char32_t Text = 0;

	int Width = 0;
	int Height = 0;
};
