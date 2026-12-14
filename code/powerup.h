/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "anim.hh"

#include <string_view>


// The [Powerups] entry of one crate result.
struct PowerupStruct {
	// The relative odds of this result.
	int Shares = 0;

	// The animation played when a crate gives this result.
	AnimType Anim = ANIM_NONE;

	// A value whose meaning depends on the result.
	double Data = 0.0;

	// The Red Alert 2 water column. Outside a campaign, a result without it becomes money on water.
	bool IsWaterAllowed = false;

	void Read(std::string_view value);

	// Reads or writes the entry in a save game.
	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Shares);
		stream.Serialize(Anim);
		stream.Serialize(Data);
		stream.Serialize(IsWaterAllowed);
	}
};
