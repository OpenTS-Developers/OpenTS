/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "newmenu.h"

#include "_pk.h"
#include "addon.h"
#include "ccfile.h"
#include "grphmenu.h"
#include "init.h"
#include "loaddlg.h"
#include "mixfile.h"
#include "movie.h"
#include "vector.h"


NewMenuClass * Get_New_Menu(void)
{
	static NewMenuClass _menu;

	return(&_menu);
}


void Draw_Menu_Background(void)
{
	Load_Title_Page(Get_New_Menu()->Background, true);
}


NewMenuClass::NewMenuClass(void) :
	MixFile(NULL),
	GameMode(-1),
	Background(NULL)
{
	if (CCFileClass("GMENU.MIX").Is_Available()) {
		MixFile = new MFCD("GMENU.MIX", &FastKey);
		if (CCFileClass("Loading.PCX").Is_Available()) {
			Background = new char[16];
			strcpy(Background, "Loading.PCX");
		}
	}

	if (Background == NULL) {
		Background = new char[10];
		strcpy(Background, "Title.PCX");
	}
}


NewMenuClass::~NewMenuClass(void)
{
	delete [] Background;
	delete MixFile;
}


__forceinline int NewMenuClass::Game_Select_Loop(NewMenuClass * menu)
{
	int item = 0;

	while (true) {
		switch (menu->GameMode) {
			default:
				if (Addon_Installed(ADDON_FIRESTORM)) {
					item = menu->Select_Game_Type();
				} else {
					item = GMENU_TIBSUN;
				}
				switch (item) {
					case GMENU_TIBSUN:
						menu->GameMode = 0;
						if (CCFileClass("TS_Title.VQA").Is_Available()) {
							Play_Movie("TS_Title.VQA", THEME_NONE, false, true, false);
						}
						continue;

					case GMENU_FIRESTORM:
						menu->GameMode = 1;
						if (CCFileClass("FS_Title.VQA").Is_Available()) {
							Play_Movie("FS_Title.VQA", THEME_NONE, false, true, false);
						}
						continue;

					case GMENU_BACK:
						continue;
				}

				switch (item) {
					case NSEL_EXIT:
						return(NSEL_EXIT);

					case NSEL_VERSION:
						return(NSEL_VERSION);

					case NSEL_VIEW_CREDITS:
						return(NSEL_VIEW_CREDITS);
				}
				break;

			case 0:
				item = menu->Display_Tiberian_Sun_Menu();
				if (item == GMENU_BACK) {
					menu->GameMode = -1;
					continue;
				}
				return(item);

			case 1:
				item = menu->Display_Firestorm_Menu();
				if (item == GMENU_BACK) {
					menu->GameMode = -1;
					continue;
				}
				return(item);
		}
	}
}


int NewMenuClass::Process_Game_Select(void)
{
	if (MixFile == NULL) {
		return(NSEL_OLD_MENU);
	}

	return(Game_Select_Loop(this));
}


int NewMenuClass::Display_Game_Select_Menu(char const * section)
{
	static DynamicVectorClass<int> options;
	return(Display_Menu(section, options));
}


// options are the IDs of the items to disable.
int NewMenuClass::Display_Menu(char const * section, DynamicVectorClass<int> & options)
{
	GraphicMenu * menu = Do_Graphic_Menu("NewMenu.INI", section);

	if (menu == NULL) {
		return(NSEL_OLD_MENU);
	}

	delete Background;
	char const * bgname = menu->BackgroundName.Peek();
	if (bgname == NULL) {
		bgname = "Title.PCX";
	}
	Background = new char[strlen(bgname) + 1];
	strcpy(Background, bgname);

	for (int option : options) {
		menu->Set_Item_Enabled(option, false);
	}

	int result = menu->Presentation();
	delete menu;
	return((int)result);
}


int NewMenuClass::Select_Game_Type(void)
{
	int result;

	Disable_Addon(ADDON_ANY);

	bool retry = true;
	while (retry) {
		result = Display_Game_Select_Menu("MainMenu");
		switch (result) {
			case GMENU_TIBSUN:
				Disable_Addon(ADDON_ANY);
				Set_Required_Addon(ADDON_BASE_GAME);
				retry = false;
				break;

			case GMENU_FIRESTORM:
				Disable_Addon(ADDON_ANY);
				Enable_Addon(ADDON_FIRESTORM);
				Set_Required_Addon(ADDON_FIRESTORM);
				retry = false;
				break;

			default:
				retry = false;
				break;
		}
	}

	Session.Read_Scenario_Descriptions();
	return(result);
}


int NewMenuClass::Display_Tiberian_Sun_Menu(void)
{
	Disable_Addon(ADDON_ANY);
	Set_Required_Addon(ADDON_BASE_GAME);

	DynamicVectorClass<int> options;

	if (!Addon_Installed(ADDON_ANY)) {
		options.Add(102);
	}

	if (!LoadOptionsClass().Files_Present()) {
		options.Add(NSEL_LOAD_MISSION);
	}

	// Westwood Online doesn't exist anymore.
	options.Add(NSEL_INTERNET);

	return(Display_Menu("TiberianSunMenu", options));
}


int NewMenuClass::Display_Firestorm_Menu(void)
{
	Disable_Addon(ADDON_ANY);
	Enable_Addon(ADDON_FIRESTORM);
	Set_Required_Addon(ADDON_FIRESTORM);

	DynamicVectorClass<int> options;
	if (!LoadOptionsClass().Files_Present()) {
		options.Add(NSEL_LOAD_MISSION);
	}

	// Westwood Online and the World Domination Tour don't exist anymore.
	options.Add(NSEL_INTERNET);
	options.Add(NSEL_WDT);

	return(Display_Menu("FirestormMenu", options));
}


GraphicMenu * Do_Graphic_Menu(const char * ini, const char * name);
