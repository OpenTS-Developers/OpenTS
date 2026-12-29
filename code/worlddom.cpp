/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "worlddom.h"

#include "_mixfile.h"
#include "_pk.h"
#include "addon.h"
#include "grphmenu.h"
#include "language/language.h"
#include "mapgen.h"
#include "mixfile.h"
#include "wdtnet.h"


using namespace WorldDominationTour;


static char g_NickName[40];	// Never set.


extern WDTPointer<WDTState> g_WDTNewState;
extern WDTPointer<WDTState> g_WDTResumedState;
extern WDTPointer<void> g_WDTUnusedPointer1;
extern WDTPointer<void> g_WDTUnusedPointer2;
extern WDTPointer<Campaign> g_WDTNewCampaign;
extern WDTPointer<Campaign> g_WDTResumedCampaign;



// Returns 2 for GDI, 3 for Nod and 0 if the player canceled.
int Do_WDT_Faction_Choice_Menu(void)
{
	GraphicMenu *gmenu = Do_Graphic_Menu("WDTChoice.ini", "WDTFactionChoiceMenu");
	if (gmenu == NULL) {
		return(0);
	}
	int rc = gmenu->Presentation();
	delete gmenu;
	switch (rc) {
		case 1: return(2);
		case 2: return(3);
	}
	return(0);
}

int g_WDTChosenSide;


// Always fails, because the server is gone. No tour can start.
bool Request_WDT_Cycle(void)
{
	return(false);
}


bool WDT_Setup_Game(bool first_time)
{
	MFCD *wdtmix = NULL;
	MFCD *wdtvoxmix = NULL;
	MFCD *localmix = NULL;

	if (CCFileClass("WDT.MIX").Is_Available()) {
		wdtmix = new MFCD("WDT.MIX", &FastKey);
	}

	if (CCFileClass("WDTVOX.MIX").Is_Available()) {
		wdtvoxmix = new MFCD("WDTVOX.MIX", &FastKey);
	}

	if (CCFileClass("Local.MIX").Is_Available()) {
		localmix = new MFCD("Local.MIX", &FastKey);
	}

	if (wdtmix != NULL && localmix != NULL) {
		bool valid = false;
		bool done = false;
		bool intro_pending = first_time;
		bool choose = first_time;
		while (!valid && !done) {

			if (choose) {
				g_WDTChosenSide = Do_WDT_Faction_Choice_Menu();
				choose = false;
			}
			if (g_WDTChosenSide == 0) {
				done = true;
			} else if (!Request_WDT_Cycle()) {
				done = true;
			} else {
				Campaign * campaign = *g_WDTNewCampaign;
				campaign->Set_Faction(g_WDTChosenSide);
				if (campaign->Is_Different_Cycle()) {
					Campaign * rcampaign = *g_WDTResumedCampaign;
					if (rcampaign != NULL && !rcampaign->Is_Different_Cycle()) {
						WDT_Review_Campaign(rcampaign);
					}
					first_time = true;
				} else {
					first_time = intro_pending;
				}
				Session.House = g_WDTChosenSide == 3 ? HOUSE_BAD : HOUSE_GOOD;
				valid = WDT_Select_Campaign(campaign, first_time);
				intro_pending = false;
				if (valid) {
					RandomMapGen.SeedData.Fixup_WDT_Settings();
				} else {
					choose = true;
				}
			}
		}

		delete wdtmix;
		delete localmix;
		delete wdtvoxmix;

		return(valid);
	}

	delete wdtmix;
	delete localmix;
	delete wdtvoxmix;

	return(false);
}


WDTPointer<WDTState> g_WDTNewState;
WDTPointer<WDTState> g_WDTResumedState;
WDTPointer<void> g_WDTUnusedPointer1;
WDTPointer<void> g_WDTUnusedPointer2;
WDTPointer<Campaign> g_WDTNewCampaign;
WDTPointer<Campaign> g_WDTResumedCampaign;


WDTState * WDT_Get_New_State(void)
{
	return(*g_WDTNewState);
}


/// <summary>
/// Don't delete the state yourself. The next call does it.
/// </summary>
void WDT_Start_New_Campaign(WDTState *state)
{
	g_WDTNewState = state;
	g_WDTNewCampaign = new Campaign(g_NickName, *g_WDTNewState);
}


WDTState * WDT_Get_Resumed_State(void)
{
	return(*g_WDTResumedState);
}


void WDT_Resume_Campaign(WDTState *state)
{
	g_WDTResumedState = state;
	g_WDTResumedCampaign = new Campaign(g_NickName, *g_WDTResumedState);
}


void * WDT_Get_Unused_Pointer1(void)
{
	return(*g_WDTUnusedPointer1);
}


void WDT_Set_Unused_Pointer1(void *p)
{
	g_WDTUnusedPointer1 = p;
}


void * WDT_Get_Unused_Pointer2(void)
{
	return(*g_WDTUnusedPointer2);
}


void WDT_Set_Unused_Pointer2(void *p)
{
	g_WDTUnusedPointer2 = p;
}


void * WDT_Get_New_Campaign(void)
{
	return(*g_WDTNewCampaign);
}


void * WDT_Get_Resumed_Campaign(void)
{
	return(*g_WDTResumedCampaign);
}


WDTTerritory *WDT_Get_Territory(int index)
{
	Conflict * conflict = (*g_WDTNewCampaign)->FindConflict(index);
	if (conflict != NULL) {
		return(conflict->Territory);
	}
	return(NULL);
}


bool WDT_Is_Allowed(void)
{
	return(Addon_Enabled(ADDON_FIRESTORM));
}
