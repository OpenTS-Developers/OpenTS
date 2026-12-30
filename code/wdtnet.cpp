/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "wdtnet.h"

#include "packet.h"
#include "session.h"

#include <cstdio>
#include <new>

#define PEEK(data) (*((unsigned char*)(data)))
#define PEEK_AT(data, pos) (*((unsigned char*)(data) + pos))


WDTTerritory::WDTTerritory(void)
{
	Index = 0;
	UnitCount = 10;
	TechLevel = 10;
	StartingCredits = 10000;
	Seed = 0;
	Width = 1;
	Height = 1;
	NumPlayers = 2;
	Biome = 3;
	Time = 0;
	CliffsMin = 0;
	CliffsMax = 100;
	CliffsDefault = 50;
	AccessibilityMin = 0;
	AccessibilityMax = 100;
	AccessibilityDefault = 50;
	HillsMin = 0;
	HillsMax = 100;
	HillsDefault = 50;
	WaterMin = 0;
	WaterMax = 100;
	WaterDefault = 50;
	TiberiumAmountMin = 1;
	TiberiumAmountMax = 100;
	TiberiumAmountDefault = 50;
	TiberiumFieldsMin = 0;
	TiberiumFieldsMax = 100;
	TiberiumFieldsDefault = 50;
	VegetationMin = 0;
	VegetationMax = 100;
	VegetationDefault = 50;
	CitiesMin = 0;
	CitiesMax = 100;
	CitiesDefault = 50;
	Booleans = -1;
	UserModBooleans = -1;
}


WDTTerritory::~WDTTerritory(void)
{
	//nothing
}


GameOptionsType *WDTTerritory::Get_Game_Options(void)
{
	GameOptionsType *opts = new GameOptionsType;

	opts->Bases = Bases;
	opts->Credits = StartingCredits;
	opts->BridgeDestruction = BridgeDestruction;
	opts->Goodies = Goodies;
	opts->Ghosts = true;
	opts->UnitCount = UnitCount;
	opts->AIPlayers = false;
	opts->AlliesAllowed = AlliesAllowed;
	opts->HarvTruce = HarvTruce;
	opts->CTF = false;
	opts->FogOfWar = FogOfWar;
	opts->MCVRedeploy = MCVRedeploy;
	opts->AITakeover = true;

	return(opts);
}


WDTState::WDTState(void)
{
	MapID=0;
	CycleID=0;
	NumTerritories=0;
	NumTicks=0;
	TickTime=1000000;
	Territories = NULL;
	OwnerHistory = NULL;
}


// A packet with a NACK field has no data. The state then stays empty.
WDTState::WDTState(void *data) :
	Territories()
{
	PacketClass *packet = new PacketClass((char *)data);

	int size_mpvc = 0;
	int size_hsvc = 0;
	int size_sdsc = 0;
	int size_ldsc = 0;
	int size_wurl = 0;
	int size_temp = 0;

	ShortDesc = NULL;
	LongDesc = NULL;
	WebURL = NULL;
	MapID = 0;
	CycleID = 0;
	CycleLength = 0;
	NumTerritories = 0;
	NumTicks = 0;
	TickTime = 0;
	OwnerHistory = NULL;

	if (packet->Get_Field("NACK", NULL, size_temp)) {
		delete packet;
	} else {
		// TOTK is only sent for a finished cycle.
		if (packet->Get_Field("TOTK", CycleLength)) {
			IsPreviousCycle = true;
			CycleLength++;
			NumTicks = CycleLength;
		} else {
			IsPreviousCycle = false;
			packet->Get_Field("CRTK", NumTicks);
			NumTicks++;
			packet->Get_Field("CYLN", CycleLength);
			CycleLength++;
		}

		packet->Get_Field("WURL", NULL, size_wurl);
		packet->Get_Field("SDSC", NULL, size_sdsc);
		packet->Get_Field("LDSC", NULL, size_ldsc);

		if (!IsPreviousCycle) {
			packet->Get_Field("MPVC", NULL, size_mpvc);
		}
		packet->Get_Field("HSVC", NULL, size_hsvc);

		ShortDesc = new char[size_sdsc];
		LongDesc = new char[size_ldsc];
		WebURL = new char[size_wurl];

		unsigned char *hsvc_ptr = new unsigned char[size_hsvc];
		unsigned char *mpvc_ptr = NULL;

		if (!IsPreviousCycle) {
			mpvc_ptr = new unsigned char[size_mpvc];
			memset(mpvc_ptr, 0, size_mpvc);
		}

		memset(ShortDesc, 0, size_sdsc);
		memset(LongDesc, 0, size_ldsc);
		memset(WebURL, 0, size_wurl);
		memset(hsvc_ptr, 0, size_hsvc);

		packet->Get_Field("CMID", MapID);
		packet->Get_Field("CYID", CycleID);

		if (IsPreviousCycle) {
			TickTime = 0;
		} else {
			packet->Get_Field("TICC", TickTime);
		}

		packet->Get_Field("SDSC", ShortDesc, size_sdsc);
		packet->Get_Field("LDSC", LongDesc, size_ldsc);
		packet->Get_Field("WURL", WebURL, size_wurl);

		if (!IsPreviousCycle) {
			packet->Get_Field("MPVC", mpvc_ptr, size_mpvc);
		}

		packet->Get_Field("HSVC", hsvc_ptr, size_hsvc);

		if (!IsPreviousCycle) {
			Create_Territories(mpvc_ptr, size_mpvc);
		} else {
			// A finished cycle comes without the territories.
			NumTerritories = 30;
		}

		Create_History(hsvc_ptr, size_hsvc);

		delete [] hsvc_ptr;

		if (!IsPreviousCycle) {
			delete [] mpvc_ptr;
		}

		delete packet;
	}
}


WDTState::~WDTState(void)
{
	if (!IsPreviousCycle) {
		for (int i = 0; i < (int)NumTerritories; i++) {
			if (Territories[i] != NULL) {
				delete Territories[i];
			}
		}
	}
	Territories.Delete_All();
	Territories.Clear();

	if (LongDesc != NULL) {
		delete [] LongDesc;
	}
	if (ShortDesc != NULL) {
		delete [] ShortDesc;
	}
	if (WebURL != NULL) {
		delete [] WebURL;
	}

	if (OwnerHistory != NULL) {
		for (int i = 0; i < (int)NumTicks; i++) {
			if (OwnerHistory[i] != NULL) {
				delete [] OwnerHistory[i];
			}
		}
		delete [] OwnerHistory;
	}
}


bool WDTState::Has_Owner_History(void)
{
	if (OwnerHistory != NULL) {
		return(true);
	}
	return(false);
}


bool WDTState::Is_Previous_Cycle(void)
{
	return(IsPreviousCycle);
}


// Each territory takes 2 bits, and each tick starts at a new byte.
bool WDTState::Create_History(void *data, int count)
{
	int i;

	if (4 * count < NumTicks * NumTerritories) {
		return(false);
	}

	OwnerHistory = new unsigned char *[NumTicks];

	for (i = 0; i < NumTicks; i++) {
		OwnerHistory[i] = new unsigned char[NumTerritories];
	}

	int pos = 0;
	int index = 0;

	for (int tick = 0; tick < NumTicks; tick++) {
		for (unsigned int territory = 0; territory < NumTerritories; territory++) {
			// index is the position in the byte. The names of the owners are only used as 0 to 3
			// here.
			switch (index) {
				case CONTESTED:
					OwnerHistory[tick][territory] = (PEEK_AT(data, pos)) & 3;
					break;

				case GDI:
					OwnerHistory[tick][territory] = (PEEK_AT(data, pos) >> 2) & 3;
					break;

				case NOD:
					OwnerHistory[tick][territory] = (PEEK_AT(data, pos) >> 4) & 3;
					break;

				default: // UNASSIGNED
					OwnerHistory[tick][territory] = (PEEK_AT(data, pos) >> 6) & 3;
					break;
			}

			index++;
			if (index == 4) {
				index = 0;
				pos++;
			}
		}

		if (index) {
			index = 0;
			pos++;
		}
	}
	return(true);
}


// Single bytes are sent with 128 added.
bool WDTState::Create_Territories(void * data, int size)
{
	NumTerritories = 0;

	if (size < MIN_TERRITORY_DATA_SIZE) {
		return(false);
	}

	int pos = 0;
	while (pos < size) {
		if (pos + MIN_TERRITORY_DATA_SIZE > size) {
			return(false);
		}

		WDTTerritory * terr = new WDTTerritory;
		memset(terr, 0, sizeof(*terr));

		terr->Index = NumTerritories;

		terr->Seed = PEEK_AT(data, pos++) << 8;
		terr->Seed += PEEK_AT(data, pos++);
		terr->UnitCount = PEEK_AT(data, pos++) - 0x80;
		terr->TechLevel = PEEK_AT(data, pos++) - 0x80;
		terr->StartingCredits = PEEK_AT(data, pos++) << 8;
		terr->StartingCredits += PEEK_AT(data, pos++);
		terr->Biome = PEEK_AT(data, pos++) - 0x80;
		terr->Time = PEEK_AT(data, pos++) - 0x80;
		terr->Width = PEEK_AT(data, pos++) - 0x80;
		terr->Height = PEEK_AT(data, pos++) - 0x80;
		terr->NumPlayers = PEEK_AT(data, pos++) - 0x80;
		terr->Veinholes = PEEK_AT(data, pos++) - 0x80;

		// In each group of three, a byte with the high bit set is the last. The remaining values
		// repeat it.
		terr->CliffsMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->CliffsMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->CliffsDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		terr->AccessibilityMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->AccessibilityMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->AccessibilityDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		terr->HillsMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->HillsMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->HillsDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		terr->TiberiumAmountMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->TiberiumAmountMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->TiberiumAmountDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		terr->TiberiumFieldsMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->TiberiumFieldsMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->TiberiumFieldsDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		terr->WaterMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->WaterMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->WaterDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		terr->VegetationMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->VegetationMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->VegetationDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		terr->CitiesMin = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->CitiesMax = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos) - 0x80 : PEEK_AT(data, pos++);
		terr->CitiesDefault = PEEK_AT(data, pos) > 0x7F ? PEEK_AT(data, pos++) - 0x80 : PEEK_AT(data, pos++);

		// The highest byte comes first.
		terr->UserModBooleans = PEEK_AT(data, pos++) << 24;
		terr->UserModBooleans += PEEK_AT(data, pos++) << 16;
		terr->UserModBooleans += PEEK_AT(data, pos++) << 8;
		terr->UserModBooleans += PEEK_AT(data, pos++);

		terr->Booleans = PEEK_AT(data, pos++) << 24;
		terr->Booleans += PEEK_AT(data, pos++) << 16;
		terr->Booleans += PEEK_AT(data, pos++) << 8;
		terr->Booleans += PEEK_AT(data, pos++);

		Territories.Add(terr);
		NumTerritories++;
	}
	return(true);
}


// For debugging. The caller has to delete the text.
char *WDTState::To_String(void)
{
	int i;

	char *retstr = new char[100000];
	char *tempbuf = new char[2048];
	memset(retstr, 0, 100000);
	memset(tempbuf, 0, 2048);

	sprintf(tempbuf, "WDTState::To_String printout\n");
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "----------------------------\n");
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "ShortDesc: %s\n", ShortDesc);
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "LongDesc: %s\n", LongDesc);
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "MapID: %d\n", MapID);
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "CycleID: %d\n", CycleID);
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "NumTerritories: %d\n", NumTerritories);
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "NumTicks: %d\n", NumTicks);
	strcat(retstr, tempbuf);
	sprintf(tempbuf, "TickTime: %d seconds\n", TickTime);
	strcat(retstr, tempbuf);

	for (i = 0; i < (int)NumTerritories; i++) {
		sprintf(tempbuf, "Territory #%d\n", i);
		strcat(retstr, tempbuf);
		sprintf(tempbuf, "-------------\n");
		strcat(retstr, tempbuf);
		sprintf(tempbuf, "%s", Territories[i]->To_String());
		strcat(retstr, tempbuf);
	}

	for (i = 0; i < (int)NumTicks; i++) {
		sprintf(tempbuf, "Tick #%d\n", i);
		strcat(retstr, tempbuf);
		sprintf(tempbuf, "--------\n");
		strcat(retstr, tempbuf);

		for (unsigned int k = 0; k < NumTerritories; k++) {
			sprintf(tempbuf, "Territory %d: ", k);
			strcat(retstr, tempbuf);

			if (OwnerHistory[i][k] == NOD) {
				sprintf(tempbuf, "Nod\n");
			} else if (OwnerHistory[i][k] == GDI) {
				sprintf(tempbuf, "GDI\n");
			} else {
				sprintf(tempbuf, "Contested\n");
			}
			strcat(retstr, tempbuf);

		}
	}

	delete [] tempbuf;

	return(retstr);
}


char *WDTTerritory::To_String(void)
{
	char *retbuf = new char[2048];
	char *tempbuf = new char[128];
	memset(retbuf, 0, 2048);
	memset(tempbuf, 0, 128);

	sprintf(tempbuf, "UnitCount\t\t%d\nTechLevel\t\t%d\n", UnitCount, TechLevel);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "StartingCredits\t%d\nSeed\t\t\t%d\n", StartingCredits, Seed);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Width\t\t\t%d\nHeight\t\t\t%d\n", Width, Height);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "NumPlayers\t\t%d\nBiome\t\t\t%d\n", NumPlayers, Biome);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Time\t\t\t%d\nCliffsMin\t\t%d\n", Time, CliffsMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "CliffsMax\t\t%d\nHillsMin\t\t%d\n", CliffsMax, HillsMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "HillsMax\t\t%d\nAccessibilityMin\t%d\n", HillsMax, AccessibilityMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "AccessibilityMax\t%d\nWaterMin\t\t%d\n", AccessibilityMax, WaterMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "WaterMax\t\t%d\nTiberiumAmountMin\t%d\n", WaterMax, TiberiumAmountMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "TiberiumAmountMax\t%d\nTiberium_Fields_Min\t%d\n", TiberiumAmountMax, TiberiumFieldsMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "TiberiumFieldsMax\t%d\nVegetationMin\t\t%d\n", TiberiumFieldsMax, VegetationMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "VegetationMax\t\t%d\nCitiesMin\t\t%d\n", VegetationMax, CitiesMin);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "CitiesMax\t\t%d\nTime transitions\t\t%d\n", CitiesMax, TimeTransitions);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Tiberium Creatures\t%d\nAllies\t\t\t%d\n", TiberiumCreatures, AlliesAllowed);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Harvester Truce\t\t%d\nBases\t\t\t%d\n", HarvTruce, Bases);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Re-deployable MCV\t%d\nFog of War\t\t%d\n", MCVRedeploy, FogOfWar);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Destroyable Bridges\t%d\nCrates\t\t\t%d\n", BridgeDestruction, Goodies);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Blue tiberium\t\t%d\n", BlueTiberium);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "Veinholes\t\t%d\nCliffsDefault\t\t%d\n", Veinholes, CliffsDefault);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "HillsDefault\t\t%d\nAccessibilityDefault\t\t%d\n", HillsDefault, AccessibilityDefault);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "WaterDefault\t\t%d\nTiberiumAmountDefault\t\t%d\n", WaterDefault, TiberiumAmountDefault);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "TiberiumFieldsDefault\t\t%d\nVegetationDefault\t\t%d\n", TiberiumFieldsDefault, VegetationDefault);
	strcat(retbuf, tempbuf);
	sprintf(tempbuf, "CitiesDefault\t\t%d\n", CitiesDefault);
	strcat(retbuf, tempbuf);
	delete [] tempbuf;

	return(retbuf);
}
