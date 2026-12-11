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


/// <summary>
/// Creates a campaign and adds it to the campaign list.
/// The campaign starts out with its name as the display description; the rules will
/// normally supply a proper one later.
/// </summary>
/// <param name="name">The name of the campaign as it appears in the rules.</param>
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


/// <summary>
/// Destroys this campaign and removes it from the campaign list.
/// </summary>
CampaignClass::~CampaignClass(void)
{
	Campaigns.Delete(this);
}


/// <summary>
/// Converts a campaign name into a campaign identifier.
/// </summary>
/// <param name="name">The campaign name to search for. Case is ignored.</param>
/// <returns>Returns with the campaign found, or CAMPAIGN_NONE if there is no
/// such campaign.</returns>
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


/// <summary>
/// Fetches this campaign's settings from the rules.
/// This routine picks up the disc the campaign lives on, the scenario it starts
/// with, the movie that closes it out, and the expansion it requires.
/// </summary>
/// <param name="ini">The rules database to read the campaign settings from.</param>
/// <returns>bool; Was the campaign found and read?</returns>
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


/// <summary>
/// Creates the campaign list from the rules.
/// This routine walks the Battles section and gives every campaign named there a
/// CampaignClass object, creating one where none exists yet and then letting each
/// campaign fetch its own settings.
/// </summary>
/// <param name="ini">The rules database to read the campaign list from.</param>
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
