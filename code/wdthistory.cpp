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

using namespace WorldDominationTour;


History::History(WDTState * state) :
	TourState(state)
{
}


State History::Get_State(unsigned int tick)
{
	return(State(TourState, tick));
}


bool History::Is_Tick_Valid(unsigned int ticks)
{
	return(TourState != NULL && ticks < TourState->NumTicks);
}


History::~History(void)
{
}
