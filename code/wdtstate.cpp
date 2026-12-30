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


State::State(void) :
	TourState(0),
	Owners(NULL)
{
	//nothing
}


State::State(WDTState * state, unsigned int tick) :
	TourState(state),
	Owners(NULL)
{
	if (state != NULL) {
		if (tick < state->NumTicks) {
			Owners = state->OwnerHistory[tick];
		}
	}
}


State::State(State const & that)
{
	TourState = that.TourState;
	Owners = that.Owners;
}


State & State::operator=(State const & that)
{
	TourState = that.TourState;
	Owners = that.Owners;
	return(*this);
}


bool State::operator==(State const & that)
{
	return(TourState == that.TourState && Owners == that.Owners);
}


State::TerritoryState State::Get_Territory_State(unsigned int territory)
{
	if (TourState != NULL && Owners != NULL && territory < TourState->NumTerritories) {
		switch (Owners[territory]) {
			case WDTState::CONTESTED:
				return(State::DISPUTED);
			case WDTState::GDI:
				return(State::GDI);
			case WDTState::NOD:
				return(State::NOD);
		}
	}
	return(State::UNASSIGNED);
}


State::~State(void)
{
	//nothing
}


/// <summary>
/// player_faction is 2 for GDI and 3 for Nod.
/// </summary>
int State::Count_Owned_Territories(int player_faction)
{
	if (TourState && Owners) {
		int count = 0;
		unsigned char * owners = Owners;
		unsigned int i = TourState->NumTerritories;

		while (i--) {
			unsigned int owner = *owners;
			owners++;
			switch (owner) {
				case WDTState::CONTESTED:
					break;

				case WDTState::GDI:
					if (player_faction == 2) {
						count++;
					}
					break;

				case WDTState::NOD:
					if (player_faction == 3) {
						count++;
					}
					break;
			}
		}
		return(count);
	}
	return(0);
}
