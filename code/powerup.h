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


struct PowerupStruct {
	// Weight for the random choice.
	int Shares = 0;

	AnimType Anim = ANIM_NONE;

	// The meaning depends on the crate. Percentages are stored as fractions.
	double Data = 0.0;

	// If this is false, a crate on water gives money instead.
	bool IsWaterAllowed = false;

	void Read(std::string_view value);

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Shares);
		stream.Serialize(Anim);
		stream.Serialize(Data);
		stream.Serialize(IsWaterAllowed);
	}
};
