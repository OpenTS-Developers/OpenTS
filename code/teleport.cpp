/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#include "always.h"

#include "teleport.h"

#include "foot.h"
#include "globals.h"
#include "savestream.h"


TeleportLocomotionClass::TeleportLocomotionClass(void) :
	BASECLASS(),
	DestinationCoord(COORD_NONE)
{
}


bool TeleportLocomotionClass::Is_Moving(void)
{
	if (DestinationCoord != COORD_NONE) {
		return(true);
	}
	return(false);
}


bool TeleportLocomotionClass::Is_Stationary(void)
{
	if (Is_Moving() == false) {
		return(true);
	}
	return(false);
}


Coord TeleportLocomotionClass::Destination(void)
{
	if (Is_Moving()) {
		return(DestinationCoord);
	}
	return(LinkedTo->PositionCoord);
}


void TeleportLocomotionClass::Move_To(Coord to)
{
	DestinationCoord = to;
}


void TeleportLocomotionClass::Stop_Moving(void)
{
	DestinationCoord = COORD_NONE;
}


bool TeleportLocomotionClass::Process(void)
{
	if (Is_Moving()) {
		LinkedTo->Mark(MARK_UP);
		LinkedTo->PositionCoord = DestinationCoord;
		LinkedTo->Mark(MARK_DOWN);
		Stop_Moving();
		LinkedTo->Per_Cell_Process(PCP_END);
		LinkedTo->Look();
	}
	return(false);
}


ClassID TeleportLocomotionClass::Class_ID(void) const
{
	return(ClassID_TeleportLocomotion);
}


void TeleportLocomotionClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(DestinationCoord);
}


LayerType TeleportLocomotionClass::In_Which_Layer(void)
{
	return(LAYER_GROUND);
}
