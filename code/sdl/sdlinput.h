/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <SDL3/SDL_events.h>

#include <deque>


// The keys that are held down, as Windows virtual keys. SDL doesn't report keys that were pressed
// before the window got the focus, so we ask Windows about them.
class SDLInputStateClass
{
	public:
		SDLInputStateClass(void);

		void Reset(void);

		void Note_Queued_Key(SDL_KeyboardEvent const & key);

		bool Track_Key(SDL_KeyboardEvent const & key);

		void Focus_Gained(void);
		void Hold_Windows_Keys(void);

		void Focus_Lost(void);

		void Drop_Released_Keys(void);

		int Modifiers(void) const;

		bool Key_Down(int virtualkey);
		bool Key_Toggled(int virtualkey) const;

	private:
		struct RightAltPress
		{
			Uint64 Timestamp;
			bool AltGr;
		};

		bool HeldKeys[256]; // By virtual key.
		// The virtual key of each key that is down, or 0.
		unsigned char PressedAs[SDL_SCANCODE_COUNT];
		SDL_Keymod KeyModifiers;

		// Presses of the right Alt key that Track_Key hasn't seen yet.
		std::deque<RightAltPress> RightAltPresses;

		bool AltGr;

		bool Unreported[256]; // Keys that are down according to Windows, but not to SDL.
		int UnreportedCount;

		void Rebuild_Held_Keys(void);
		void Press_Key(SDL_Scancode scancode, int virtualkey, bool down);
		bool Unreported_Key(int virtualkey) const;
		void Report_Key(int virtualkey);
		bool Pressed_As_AltGr(Uint64 timestamp);
		void Release_Unreported_Keys(bool all);
};
