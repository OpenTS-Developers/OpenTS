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

/* $Header: /CounterStrike/THEME.H 1     3/03/97 10:26a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : THEME.H                                                      *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : August 14, 1994                                              *
 *                                                                                             *
 *                  Last Update : August 14, 1994   [JLB]                                      *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "audio/audiohandle.h"
#include "stimer.h"
#include "vector.h"

#include "side.hh"
#include "theme.hh"

#include <stdlib.h>
#include <vector>

class CCINIClass;
class INIClass;

struct ThemeControl {
	ThemeControl(void);
	bool Fill_In(INIClass const & ini);
	bool Allows_Side(SideType side) const;

	char Name[256];
	char Fullname[64];
	char Sound[256];	// File name without extension. Empty if it is the same as Name.
	char File[_MAX_FNAME+_MAX_EXT];
	int Scenario;			// Scenario when it first becomes available.
	float Duration;			// In minutes. Only used if the length of the file is unknown.
	float Volume;
	int RequiredAddon;		// 0 for none.
	bool Normal;			// Allowed in normal game play?
	bool Repeat;			// Always repeat this score?
	bool StartFailed = false;
	bool Available;			// Is the score available?
	float Measured;			// In seconds. Negative until the file was read, 0 if the length is unknown.
	std::vector<SideType> Owners;	// Empty if all sides can hear it.

	private:
		void Read_Sides(char const * text);
};

class ThemeClass
{
	private:
		char const * Theme_File_Name(ThemeType theme);
		bool Start(ThemeType theme, bool fadein);
		bool Loops(ThemeType theme) const;
		float Level(ThemeType theme) const;
		void Discard_Interruption(void);
		void Retire(int ms);

		AudioHandle Current;
		AudioHandle Fading;
		ThemeType Score;			// Score number currently being played.
		ThemeType Pending;			// Score to play next.

		int Volume;	// 0 to 255.

		bool IsRepeat;

		bool IsShuffle;

		DynamicVectorClass<ThemeControl *> Themes;

		ThemeType LastEnded;

		unsigned RetryAt;	// In milliseconds, see AudioEngine.Now_Ms.

		bool NoneAllowedLogged;

		bool FadeInNext;

		int FadeOutMs;
		int CrossFadeMs;

		float IonStormLevel;
		float StormLevel;

		bool IsPaused;

		struct InterruptionClass {
			bool Active = false;
			bool Intact = false;	// No other song was queued since then.
			ThemeType Theme = THEME_NONE;
			AudioHandle Handle;
			ThemeType Score = THEME_NONE;
			ThemeType Pending = THEME_NONE;
			ThemeType LastEnded = THEME_NONE;
			bool FadeInNext = false;
		} Interrupt;

		static constexpr float DEFAULT_ION_STORM_LEVEL = 0.33f;

		enum {
			DEFAULT_FADE_OUT_MS = 1500,
			FADE_CUT_MS = 100,
			RETRY_MS = 1000,
			PAUSE_FADE_MS = 250
		};

	public:
		ThemeClass(void);

		ThemeType From_Name(char const * name) const;
		ThemeType Next_Song(ThemeType index) const;
		ThemeType What_Is_Playing(void) const {return(Score);}
		bool Is_Allowed(ThemeType index) const;
		bool Is_Regular(ThemeType theme) const {return(theme != THEME_NONE && Themes[theme]->Normal);}
		char const * Base_Name(ThemeType index) const;
		char const * Full_Name(ThemeType index) const;
		int Max_Themes(void) const {return(Themes.Count());}
		AudioHandle Play_Song(ThemeType index);
		bool Still_Playing(void) const;
		int Track_Length(ThemeType index) const;
		void Scan(void);
		void AI(void);
		void Fade_Out(void) {Queue_Song(THEME_QUIET);}
		void Queue_Song(ThemeType index);
		void Stop(bool fade = false);
		void Pause(void);
		void Resume(void);
		void Begin_Interruption(ThemeType theme);
		void End_Interruption(void);
		void Set_Storm_Level(bool storm, bool instant);
		void Set_Shuffle(bool on) {IsShuffle = on;}
		void Set_Repeat(bool on);
		bool Is_Shuffle(void) const {return(IsShuffle);}

		void Set_Volume(int volume);

		void Init_Themes(CCINIClass const & ini);
		void Read_General(INIClass const & ini);
		void Free_Themes(void);
};

extern ThemeClass Theme;
