/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


enum AttackControllerType {
	ATTACKCTRL_AUTO,	// Depends on the projectile and CurleyShuffle.
	ATTACKCTRL_HOVER,	// Stays in place between salvos.
	ATTACKCTRL_SHUFFLE,	// Moves to a new place after each salvo.
	ATTACKCTRL_STRAFE,	// Fires while flying over the target.

	ATTACKCTRL_COUNT
};
