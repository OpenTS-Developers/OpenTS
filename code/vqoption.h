/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

enum VQOptionType {
	OPTION_PLAY_FROM_MIXFILE,		// use mixfile instead of ccfile
	OPTION_1,						// Skip frames if the movie falls behind.
	OPTION_USE_LOOPS,				// Play the loops that are set in VQHandle.
	OPTION_NO_AUDIO,
	OPTION_SIMPLE_TIMER_CALLBACK,
	OPTION_5,
	OPTION_6,
	OPTION_7,
	OPTION_8,
	OPTION_9,
	OPTION_10,						// See VQACFGF_HALFSIZE.
	OPTION_ALTERNATE_UNVQ,
	OPTION_12,						// See VQACFGF_NOTRANS.
	OPTION_13,
	OPTION_14,
	OPTION_NO_BUFFER,
	OPTION_16,
	OPTION_17,

	VQ_OPTION_COUNT,

	OPTION_SLOTS = 8,
	OPTION_SHIFT = 3,
};


void Initialize_Options(void);
void Set_Option(int flag);
void Clear_Option(int flag);
bool Get_Option(int flag);
int Toggle_Option(int flag);
