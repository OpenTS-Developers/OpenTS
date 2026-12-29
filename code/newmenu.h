/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "_mixfile.h"

template<class T> class DynamicVectorClass;

// The IDs of the items in NewMenu.INI.
enum {
	NSEL_EXIT,
	NSEL_START_NEW_GAME,
	NSEL_LOAD_MISSION,
	NSEL_LAN,
	NSEL_INTERNET,
	NSEL_SERIAL_MODEM,	// Unused, but the numbers of the others must not change.
	NSEL_SKIRMISH,
	NSEL_WDT,
	NSEL_OPTIONS,
	NSEL_9,
	NSEL_INTRO,
	NSEL_VERSION,
	NSEL_VIEW_CREDITS,
	NSEL_OLD_MENU,		// The files of the graphic menu are missing.

	GMENU_TIBSUN = 100,
	GMENU_FIRESTORM = 101,
	GMENU_BACK = 102
};

class NewMenuClass
{
	public:
		NewMenuClass(void);
		~NewMenuClass(void);
		int Process_Game_Select(void);

	private:
		static __forceinline int Game_Select_Loop(NewMenuClass * menu);
		int Display_Game_Select_Menu(char const * section);
		int Display_Menu(char const * section, DynamicVectorClass<int> & options);
		int Select_Game_Type(void);
		int Display_Tiberian_Sun_Menu(void);
		int Display_Firestorm_Menu(void);

	public:
		MFCD * MixFile;

		int GameMode;	// 0 for Tiberian Sun, 1 for Firestorm, -1 if the player hasn't chosen yet.

		char * Background;
};

NewMenuClass * Get_New_Menu(void);
void Draw_Menu_Background(void);

extern DynamicVectorClass<int> NewMenuOptions;
