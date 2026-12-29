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

/* $Header: /CounterStrike/OPTIONS.H 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : OPTIONS.H                                                    *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : June 8, 1994                                                 *
 *                                                                                             *
 *                  Last Update : June 8, 1994   [JLB]                                         *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "keyboard.h"

#include "diff.hh"

class OptionsClass {
	public:
		enum {
			MAX_SCROLL_SETTING=7,
			MAX_SPEED_SETTING=7,
			MAX_DETAIL_SETTING=3,
			MAX_DIFFICULTY_SETTING=DIFF_COUNT
		};

		OptionsClass(void);

		void One_Time(void);

		void Fixup_Palette(void) const;
		void Set_Shuffle(bool on);
		void Set_Repeat(bool on);
		void Set_Score_Volume(float volume, bool feedback);
		void Set_Sound_Volume(float volume, bool feedback);
		void Set_Voice_Volume(float volume, bool feedback);
		int Normalize_Delay(int delay) const;
		int Normalize_Volume(int volume) const;
		int Get_Scroll_Method(void) const;
		void Set_Game_Speed(int speed);		

		void Hotkey_Dialog(void);

		/*
		**	File I/O routines
		*/
		void Load_Settings(void);
		void Save_Settings(void);

		void Set(void);

		// The setting of the player, 0 is the fastest. The game runs at Session.Options.GameSpeed.
		int GameSpeed;

		int Difficulty;

		int ScrollMethod;	// 0 to 2, see ScrollClass.
		// 0 is the fastest.
		int ScrollRate;					// Distance to scroll.
		bool AutoScroll;				// Does map autoscroll?

		int DetailLevel;	// 0 to 2.

		bool IsSidebarOnRight;	// Always true.

		bool SidebarCameoText;

		bool SidebarSorting;

		bool ActionLines;

		bool ToolTips;

		bool AltToRally;	// Rally points need the force-move key. If this is off, a plain click sets them.

		bool SimulateWhileUnfocused;

		int TextBackgroundColor;	// Palette index of the background of messages. 0 is none.

		int AutoSaveInterval;	// In game frames. 0 turns autosaves off.

		// -1 if they aren't set.
		int ScreenWidth;
		int ScreenHeight;

		bool StretchMovies;

		bool Fullscreen;

		// The size of the window. If they aren't set, it has the size of the game screen.
		int WindowWidth;
		int WindowHeight;

		int ScaleMode;	// A VideoScaleMode.

		bool IntegerScaling;

		bool VSync;

		int Renderer;	// A BackendRenderer.

		int CursorScale;	// 0 follows the scaling of the game screen, -1 never scales the pointer.

		bool SystemCursor;

		// The volumes go from 0 to 1.
		float SoundVolume;				// Volume for sound effects.
		float VoiceVolume;				// Volume for voices.
		float ScoreVolume;				// Volume for scores.
		bool IsScoreRepeat;				// Score should repeat?
		bool IsScoreShuffle;			// Score list should shuffle?

		unsigned short SoundLatency;	// Unused.

		/*
		**	These are the hotkeys used for keyboard control.
		*/
		KeyNumType KeyForceMove1;
		KeyNumType KeyForceMove2;
		KeyNumType KeyForceAttack1;
		KeyNumType KeyForceAttack2;
		KeyNumType KeySelect1;
		KeyNumType KeySelect2;
		KeyNumType KeyQueueMove1;
		KeyNumType KeyQueueMove2;

		bool BitmapSystemFont;

	private:

		static char const * const HotkeyName;
};
