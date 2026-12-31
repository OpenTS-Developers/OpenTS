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
		TStringID<24> IniName;

		int CDNumber;	// The side: 0 is GDI, 1 is Nod. The intro movie plays only for these two.

		char ScenarioName[_MAX_FNAME+_MAX_EXT];

		VQType FinalMovie;

		char Description[128];

		int RequiredAddon;
};

void Read_Battle_INI(CCINIClass const & ini);
