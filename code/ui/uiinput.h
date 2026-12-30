/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <array>
#include <cstddef>


enum UIInputOwner
{
	UI_INPUT_NONE,
	UI_INPUT_GAME,
	UI_INPUT_RML,		// A screen or another document.
	UI_INPUT_IMGUI,		// The developer window.
	UI_INPUT_SUPPRESSED	// Nobody, until the player releases the key or button.
};


enum UICursor
{
	UI_CURSOR_ARROW,
	UI_CURSOR_TEXT,
	UI_CURSOR_HAND,
	UI_CURSOR_RESIZE_NS,
	UI_CURSOR_RESIZE_EW,
	UI_CURSOR_RESIZE_NESW,
	UI_CURSOR_RESIZE_NWSE,
	UI_CURSOR_MOVE,
	UI_CURSOR_UNAVAILABLE,
	UI_CURSOR_COUNT
};


// In pixels, relative to the picture of the game in the window.
struct UIPointerPosition
{
	int X;
	int Y;
	bool Inside;
};


inline UIPointerPosition UI_Client_To_Overlay(int destx, int desty, int destwidth, int destheight, int clientx, int clienty)
{
	UIPointerPosition position;
	position.X = clientx - destx;
	position.Y = clienty - desty;
	position.Inside = position.X >= 0 && position.Y >= 0 && position.X < destwidth && position.Y < destheight;
	return(position);
}


bool UI_Consumes_Input(UIInputOwner owner);


// Remembers who got the press of a key or mouse button, because the same one gets the release.
class UIInputStateClass
{
	public:
		static constexpr unsigned KEY_COUNT = 256; // Virtual-key codes of Windows.
		static constexpr unsigned BUTTON_COUNT = 5;

		UIInputOwner Press_Key(unsigned key, UIInputOwner owner);
		UIInputOwner Release_Key(unsigned key);
		UIInputOwner Key_Owner(unsigned key) const;
		UIInputOwner Press_Mouse(unsigned button, UIInputOwner owner);
		UIInputOwner Release_Mouse(unsigned button);
		UIInputOwner Mouse_Owner(unsigned button) const;
		UIInputOwner Gesture_Owner(void) const;
		bool Has_UI_Mouse(void) const;
		bool Any_Owned(void) const;
		bool Any_Suppressed(void) const;
		void Cancel_UI(void);
		void Cancel_Mouse(void);
		void Cancel_Keys(void);
		void Cancel_All(void);
		void Reconcile_Cancelled_Keys(std::array<bool, KEY_COUNT> const & physical);
		void Reconcile_Cancelled_Mouse(std::array<bool, BUTTON_COUNT> const & physical);
		void Reset(void);

	private:
		std::array<UIInputOwner, KEY_COUNT> Keys {};
		std::array<UIInputOwner, BUTTON_COUNT> Buttons {};
};
