/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


// How an aircraft attacks, as set by AttackController=.
enum AttackControllerType {
	ATTACKCTRL_AUTO,		// The projectile and the global CurleyShuffle= decide.
	ATTACKCTRL_HOVER,		// Fires successive salvos from one position.
	ATTACKCTRL_SHUFFLE,		// Picks a new firing position for each salvo.
	ATTACKCTRL_STRAFE,		// Fires while flying over the target.

	ATTACKCTRL_COUNT
};
