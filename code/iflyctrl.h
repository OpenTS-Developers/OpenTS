/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "win.h"



struct IFlyControl
{
	// In leptons above the ground.
	virtual LONG Landing_Altitude(void) = 0;

	virtual LONG Landing_Direction(void) = 0;

	virtual BOOL Is_Loaded(void) = 0;

	virtual LONG Is_Strafe(void) = 0;

	// While this returns true, the aircraft must not turn.
	virtual LONG Is_Locked(void) = 0;
};
