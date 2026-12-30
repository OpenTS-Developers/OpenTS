/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "ccfile.h"
#include "ini.h"
#include "wdtnet.h"

using namespace WorldDominationTour;


int WDT_Get_Campaign_ID(const char * section)
{
	CDFileClass file("WDTHist.INI");
	if (file.Is_Available()) {
		INIClass ini;
		ini.Load(file);
		file.Close();
		return(ini.Get_Int(section, "CampaignID", -1));
	}
	return(-1);
}


Campaign::Campaign(char const *name, CampaignProperties const &props) :
	Properties(props),
	IsContinued(true),
	CycleHistory(props.TourState),
	Conflicts(4),
	PreviousTick(0),
	PlayerFaction(0)
{
	strncpy(Name, name, sizeof(Name));

	if (props.TourState != NULL) {
		State state = CycleHistory.Get_State(props.Get_Current_Tick());
		unsigned int terrnum = props.TourState->NumTerritories;
		while (terrnum--) {
			if (state.Get_Territory_State(terrnum) == State::DISPUTED) {
				DynamicVectorClass<WDTTerritory *> & territories = props.TourState->Territories;
				if (terrnum < (unsigned)territories.Count()) {
					WDTTerritory * territory = territories[terrnum];
					if (territory != NULL) {
						Conflict conflict(territory);
						Conflicts.Add(conflict);
					}
				}
			}
		}
	}

	CDFileClass file("WDTHist.INI");
	if (file.Is_Available()) {
		INIClass ini;
		ini.Load(file);
		file.Close();
		int cycle_id = ini.Get_Int(Name, "CampaignID", -1);
		CycleID = cycle_id < 0 ? 0 : cycle_id;
		// The player has seen this cycle before, so continue after the last tick that was shown.
		if (CycleID == props.Get_Cycle_ID()) {
			int previous_tick = ini.Get_Int(Name, "Previous", 0);
			PreviousTick = previous_tick < 0 ? 0 : previous_tick;
			PlayerFaction = ini.Get_Int(Name, "PlayerFaction", PlayerFaction);
		} else {
			PreviousTick = 0;
			IsContinued = false;
		}
	}
}


Campaign::~Campaign(void)
{

}


bool Campaign::Is_Different_Cycle(void)
{
	return(CycleID != Properties.Get_Cycle_ID());
}


bool Campaign::Is_Different(void)
{
	return(Is_Different_Cycle() || PreviousTick != Properties.Get_Current_Tick());
}


void Campaign::Write_INI(void)
{
	CycleID = Properties.Get_Cycle_ID();
	PreviousTick = Properties.Get_Current_Tick();
	INIClass ini;
	Load_INI(ini);
	ini.Put_Int(Name, "CampaignID", CycleID, 0);
	ini.Put_Int(Name, "Previous", PreviousTick, 0);
	CDFileClass file;
	file.Open("WDTHist.ini", 2);
	ini.Save(file);
}


void Campaign::Reset_INI(void)
{
	INIClass ini;
	Load_INI(ini);
	ini.Put_Int(Name, "CampaignID", 0, 0);
	ini.Put_Int(Name, "Previous", 0, 0);
	CDFileClass file;
	file.Open("WDTHist.ini", 2);
	ini.Save(file);
	IsContinued = false;
}


Conflict * Campaign::FindConflict(int index)
{
	for (Conflict & conflict : Conflicts) {
		if (conflict.Get_Territory_Index() == index) {
			return(&conflict);
		}
	}
	return(NULL);
}


void Campaign::Set_Faction(int faction)
{
	if (PlayerFaction != faction) {
		PlayerFaction = faction;
		INIClass ini;
		Load_INI(ini);
		ini.Put_Int(Name, "PlayerFaction", PlayerFaction);
		CDFileClass file;
		file.Open("WDTHist.ini", 2);
		ini.Save(file);
	}
}


void Campaign::Load_INI(INIClass & ini)
{
	CDFileClass file;
	file.Open("WDTHist.ini");
	if (!file.Is_Available()) {
		file.Create();
		file.Close();
		file.Open("WDTHist.ini");
	}
	ini.Load(file);
	file.Close();
}
