/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "autosave.h"

#include <cstdint>

class MultiplayerLoadClass
{
	public:

		static constexpr std::int64_t COUNTDOWN_MS = 5000;

		static bool Slot_Is_Valid(int slot) {return(slot >= 0 && slot < MULTIPLAYER_SAVE_SLOTS);}

		bool Schedule(int slot, std::int64_t now);
		bool Is_Pending(void) const {return(IsPending);}
		bool Is_Due(std::int64_t now) const;

		int Seconds_Left(std::int64_t now) const;
		std::int64_t Milliseconds_Left(std::int64_t now) const;

		int Slot(void) const {return(SlotNumber);}
		void Clear(void);

	private:

		bool IsPending = false;
		std::int64_t DueAt = 0;	// See Monotonic_Milliseconds.
		int SlotNumber = -1;
};

std::int64_t Monotonic_Milliseconds(void);
