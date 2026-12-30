/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "campaign.h"

#include "ccini.h"
#include "globals.h"
#include "sun.h"
#include "vector.h"

#include <cassert>


CampaignClass::CampaignClass(char const * name) :
	IniName(name),
	CDNumber(-1),
	FinalMovie(VQ_NONE),
	RequiredAddon(0)
{
	Campaigns.Add(this);

	ScenarioName[0] = '\0';
	strcpy(Description, IniName);
}


CampaignClass::~CampaignClass(void)
{
	Campaigns.Delete(this);
}


CampaignType CampaignClass::From_Name(char const * name)
{
	assert(name != NULL);

	for (int index = 0; index < Campaigns.Count(); index++) {
		if (stricmp(Campaigns[index]->IniName, name) == 0) {
			return(CampaignType(index));
		}
	}
	return(CAMPAIGN_NONE);
}


bool CampaignClass::Read_INI(CCINIClass const & ini)
{
	if (ini.Section_Present(IniName)) {
		CDNumber = ini.Get_Int(IniName, "CD", CDNumber);
		FinalMovie = ini.Get_VQType(IniName, "FinalMovie", FinalMovie);
		ini.Get_String(IniName, "Scenario", ScenarioName, ScenarioName, sizeof(ScenarioName));
		strupr(ScenarioName);
		ini.Get_String(IniName, "Description", Description, Description, sizeof(Description));
		RequiredAddon = ini.Get_Int(IniName, "RequiredAddon", RequiredAddon);
		return(true);
	}
	return(false);
}


void Read_Battle_INI(CCINIClass const & ini)
{
	char name[32];

	int count = ini.Entry_Count("Battles");

	for (int index = 0; index < count; index++) {

		ini.Get_String("Battles", ini.Get_Entry("Battles", index), "", name, sizeof(name));

		CampaignType ctype = CampaignClass::From_Name(name);
		CampaignClass * campaign;

		if (ctype == CAMPAIGN_NONE) {
			campaign = new CampaignClass(name);
		} else {
			campaign = Campaigns[ctype];
		}

		campaign->Read_INI(ini);
	}
}
