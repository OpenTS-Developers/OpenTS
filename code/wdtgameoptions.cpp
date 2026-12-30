/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "data.h"
#include "language/language.h"
#include "wdtnet.h"

using namespace WorldDominationTour;


GameOption::~GameOption(void)
{
	//nothing
}


bool GameOption::Is_User_Modifiable(const WDTTerritory * territory)
{
	return((territory->UserModBooleans & Bitmask) != 0);
}


void WDT_Game_Option_Append_Comma(char *str, int len)
{
	if (*str != '\0') {
		strncat(str, ", ", len);
	}
}


void RangedGameOption::Get_String(const WDTTerritory * territory, char * str, int len)
{
	int stringid = Get_In_Range_Of(territory);
	WDT_Game_Option_Append_Comma(str, len);
	// The strings are in the order of GameOptionRangeEnum.
	strncat(str, Fetch_String(StringID + stringid), len);
}


int RangedGameOption::In_Range_Of(unsigned int value)
{
	if (value <= Range0) {
		return(WDT_GAME_OPT_RANGE_VERY_LOW);
	}
	if (value <= Range1) {
		return(WDT_GAME_OPT_RANGE_LOW);
	}
	if (value >= Range3) {
		return(WDT_GAME_OPT_RANGE_VERY_HIGH);
	}
	if (value >= Range2) {
		return(WDT_GAME_OPT_RANGE_HIGH);
	}
	return(WDT_GAME_OPT_RANGE_MIDDLE);
}


int RangedGameOption::Get_Display_Priority(const WDTTerritory * territory)
{
	if (Is_User_Modifiable(territory) || Get_In_Range_Of(territory) == WDT_GAME_OPT_RANGE_MIDDLE) {
		return(WDT_GAME_OPT_USER_MOD);
	}
	return(WDT_GAME_OPT_PRIORITY);
}


int FlagGameOption::Get_Display_Priority(const WDTTerritory * territory)
{
	if (Is_User_Modifiable(territory)) {
		return(WDT_GAME_OPT_USER_MOD);
	}
	if (territory->Booleans & Bitmask) {
		return(OnValue);
	}
	return(OffValue);
}


void FlagGameOption::Get_String(const WDTTerritory * territory, char * str, int len)
{
	int stringid = (territory->Booleans & Bitmask) ? OnString : OffString;
	if (stringid != TXT_NONE) {
		WDT_Game_Option_Append_Comma(str, len);
		strncat(str, Fetch_String(stringid), len);
	}
}


int NumberOfPlayersGameOption::Get_Display_Priority(const WDTTerritory * territory)
{
	if (Is_User_Modifiable(territory)) {
		return(WDT_GAME_OPT_USER_MOD);
	}
	return(WDT_GAME_OPT_PRIORITY);
}


void NumberOfPlayersGameOption::Get_String(const WDTTerritory * territory, char * str, int len)
{
	if (!Is_User_Modifiable(territory)) {
		int stringid = territory->NumPlayers == 4 ? TXT_WDT_FOUR_PLAYER_ONLY : TXT_WDT_TWO_PLAYER_ONLY;
		if (stringid != TXT_NONE) {
			WDT_Game_Option_Append_Comma(str, len);
			strncat(str, Fetch_String(stringid), len);
		}
	}
}


int MapSizeGameOption::Get_Display_Priority(const WDTTerritory * territory)
{
	static int _table[4][4] = {
		{ WDT_GAME_OPT_PRIORITY, WDT_GAME_OPT_PRIORITY,	 WDT_GAME_OPT_PRIORITY,	 WDT_GAME_OPT_PRIORITY },
		{ WDT_GAME_OPT_PRIORITY, WDT_GAME_OPT_NORMAL,	 WDT_GAME_OPT_USER_MOD,	 WDT_GAME_OPT_PRIORITY },
		{ WDT_GAME_OPT_PRIORITY, WDT_GAME_OPT_USER_MOD,	 WDT_GAME_OPT_NORMAL,	 WDT_GAME_OPT_PRIORITY },
		{ WDT_GAME_OPT_PRIORITY, WDT_GAME_OPT_PRIORITY,	 WDT_GAME_OPT_PRIORITY,	 WDT_GAME_OPT_PRIORITY }
	};

	if (Is_User_Modifiable(territory)) {
		return(WDT_GAME_OPT_USER_MOD);
	}
	return(_table[territory->Width][territory->Height]);
}


void MapSizeGameOption::Get_String(const WDTTerritory * territory, char * str, int len)
{
	static int _table[4][4] = {
		{ TXT_WDT_MAP_TINY,	TXT_WDT_MAP_SMALL,	TXT_WDT_MAP_NARROW,	TXT_WDT_MAP_TALL_NARROW },
		{ TXT_WDT_MAP_SMALL,	TXT_WDT_MAP_SMALL,	TXT_NONE,	TXT_WDT_MAP_NARROW },
		{ TXT_WDT_MAP_SHORT,	TXT_NONE,	TXT_WDT_MAP_LARGE,	TXT_WDT_MAP_LARGE },
		{ TXT_WDT_MAP_SHORT_WIDE,	TXT_WDT_MAP_SHORT,	TXT_WDT_MAP_LARGE,	TXT_WDT_MAP_HUGE }
	};

	int stringid = _table[territory->Width][territory->Height];
	if (stringid != TXT_NONE) {
		WDT_Game_Option_Append_Comma(str, len);
		strncat(str, Fetch_String(stringid), len);
	}
}
