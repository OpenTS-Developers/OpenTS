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


CampaignProperties::~CampaignProperties(void)
{
}


CampaignProperties::CampaignProperties(WDTState * state) :
	TourState(state)
{
}


CampaignProperties::CampaignProperties(CampaignProperties const & that) :
	TourState(that.TourState)
{
}


CampaignProperties & CampaignProperties::operator=(CampaignProperties const & that)
{
	TourState = that.TourState;
	return(*this);
}


bool CampaignProperties::operator==(CampaignProperties const & that) const
{
	return(TourState == that.TourState);
}


int CampaignProperties::Get_Cycle_ID(void) const
{
	if (TourState != NULL) {
		return(TourState->CycleID);
	}
	return(0);
}


int CampaignProperties::Get_Layout(void) const
{
	return(1);
}


int CampaignProperties::Get_Map_ID(void) const
{
	if (TourState != NULL) {
		return(TourState->MapID);
	}
	return(1);
}


int CampaignProperties::Get_Current_Tick(void) const
{
	if (TourState != NULL) {
		return(TourState->NumTicks - 1);
	}
	return(0);
}


const char * CampaignProperties::Get_Short_Desc(void) const
{
	if (TourState != NULL) {
		return(TourState->ShortDesc);
	}
	return(Fetch_String(TXT_WDT_INVALID_MISSING));
}


const char * CampaignProperties::Get_Long_Desc(void) const
{
	if (TourState != NULL) {
		return(TourState->LongDesc);
	}
	return(Fetch_String(TXT_WDT_INFO_CORRUPT));
}


const char * CampaignProperties::Get_Web_URL(void) const
{
	if (TourState != NULL) {
		return(TourState->WebURL);
	}
	return("");
}
