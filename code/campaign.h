/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once
#include "stringid.h"

#include "campaign.hh"
#include "vq.hh"

#include <cstdlib>

class CCINIClass;

class CampaignClass
{
	public:
		CampaignClass(char const * name);
		~CampaignClass(void);

		bool Read_INI(CCINIClass const & ini);

		static CampaignType From_Name(char const * name);

	public:
		/*
		 * This is the campaign's name in the [Battles] list and the section its settings are
		 * read from. A longer name is cut to fit, so it never matches its own entry again.
		 */
		TStringID<24> IniName;

		/*
		 * This is the side the campaign is played as, read from its "CD" key. The key is
		 * named for the game disc the campaign shipped on, one disc per side, which is why
		 * 0 means GDI, 1 means Nod and 2 means Firestorm. Only the first two get an intro.
		 */
		int CDNumber;

		/*
		 * This is the file name of the scenario that the campaign opens with. It is forced to
		 * upper case as it is read from the rules.
		 */
		char ScenarioName[_MAX_FNAME+_MAX_EXT];

		/*
		 * This is the movie that plays once the last mission of the campaign has been won.
		 */
		VQType FinalMovie;

		/*
		 * This is the campaign's title as it appears in the mission selection list. Until the
		 * rules supply one, it is the campaign's name.
		 */
		char Description[128];

		/*
		 * This is the expansion that the campaign belongs to. The campaign is only offered to
		 * the player when that expansion is enabled; ADDON_BASE_GAME means it is always
		 * available.
		 */
		int RequiredAddon;
};

void Read_Battle_INI(CCINIClass const & ini);
