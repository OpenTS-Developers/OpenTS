/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "addon.h"

#include "_deploymentconfig.h"
#include "ccfile.h"
#include "data.h"
#include "deploymentconfig.h"
#include "language/language.h"
#include "ui/screens/menu/uimenu.h"
#include "win.h"

// One bit per AddonType. An add-on is only enabled if it is in both.
int AvailableAddOns = 1 << ADDON_BASE_GAME;
int ActiveAddOns = 1 << ADDON_BASE_GAME;
AddonType RequiredAddon = ADDON_BASE_GAME;

AddonType operator++(AddonType & val)
{
	val = AddonType(int(val) + 1);
	return(val);
}


AddonType operator--(AddonType & val)
{
	val = AddonType(int(val) - 1);
	return(val);
}


/// <summary>
/// Without an add-on, the player isn't asked. False means that they went back to the main menu.
/// </summary>
bool Select_Game_Type_Dialog(AddonType &type)
{
	type = ADDON_BASE_GAME;

	if (Addon_Installed(ADDON_ANY)) {
		UIMenuState menu;
		menu.Kind = UI_MENU_GAME_TYPE;
		menu.Title = "Select Game Type";
		menu.Wide = false;
		menu.Items.push_back(UIMenuItemType{"Tiberian Sun (Original)", ADDON_BASE_GAME, true});
		menu.Items.push_back(UIMenuItemType{"Firestorm", ADDON_FIRESTORM, true});
		menu.Items.push_back(UIMenuItemType{"Main Menu", ADDON_ANY, true});

		int chosen = UI_Menu_Dialog(menu, ADDON_ANY);

		ActiveAddOns = 1 << ADDON_BASE_GAME;
		if (chosen == ADDON_FIRESTORM) {
			Enable_Addon(ADDON_FIRESTORM);
			type = ADDON_FIRESTORM;
		} else if (chosen != ADDON_BASE_GAME) {
			return(false);
		}

		Set_Required_Addon(type);
		return(true);
	}

	return(true);
}


void Detect_Addons(void)
{
	AvailableAddOns = (1 << ADDON_BASE_GAME);
	ActiveAddOns = (1 << ADDON_BASE_GAME);

	if (CCFileClass(DeploymentConfig.RulesExpansionFile.c_str()).Is_Available() == true) {
		AvailableAddOns |= (1 << ADDON_FIRESTORM);
	}
}


bool Addon_Installed(AddonType addon)
{
	if (addon == ADDON_ANY) {
		return((AvailableAddOns & ~(1 << ADDON_BASE_GAME)) != false);
	}

	return((AvailableAddOns & (1 << addon)) != false);
}


bool Addon_Enabled(AddonType addon)
{
	if (addon == ADDON_ANY) {
		return((ActiveAddOns & AvailableAddOns & ~(1 << ADDON_BASE_GAME)) != false);
	}
	return((ActiveAddOns & AvailableAddOns & (1 << addon)) != false);
}


void Enable_Addon(AddonType addon)
{
	if (addon == ADDON_ANY) {
		ActiveAddOns = AvailableAddOns;
	} else if (addon > ADDON_BASE_GAME) {
		ActiveAddOns |= AvailableAddOns & (1 << addon);
	}
}


void Disable_Addon(AddonType addon)
{
	if (addon == ADDON_ANY) {
		ActiveAddOns = (1 << ADDON_BASE_GAME);
	} else if (addon > ADDON_BASE_GAME) {
		ActiveAddOns &= ~(1 << addon);
	}
}


bool Is_Required_Addon(AddonType addon)
{
	return(addon == RequiredAddon);
}


AddonType Get_Required_Addon(void)
{
	return(RequiredAddon);
}


void Set_Required_Addon(AddonType addon)
{
	RequiredAddon = addon;
}


const char * Get_Addon_Title(AddonType addon)
{
	static int _id[ADDON_COUNT] = {
		TXT_SHORT_TITLE,
		TXT_EXPANSION_TITLE,
	};
	return(Fetch_String(_id[addon]));
}
