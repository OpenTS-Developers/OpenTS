/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <string>

class AutosaveClass
{
	public:

		static constexpr int SLOT_COUNT = 5;

		enum class KindType {
			Campaign,
			Skirmish,
		};

		void Set_Interval(int frames);
		int Interval(void) const {return(IntervalFrames);}

		void Seed_Slots(int campaign, int skirmish);
		int Campaign_Slot(void) const {return(CampaignSlot);}
		int Skirmish_Slot(void) const {return(SkirmishSlot);}

		void Schedule(int frame);
		bool Is_Due(int frame) const;
		void Arm(void);
		bool Take_Armed(void);

		int Advance(KindType kind);

		static std::string File_Name(KindType kind, int slot);

	private:

		static int Held_Slot(int slot);

		int IntervalFrames = 0;	// 0 = autosaves are off.
		int NextFrame = -1;		// -1 = no autosave is planned.
		bool IsArmed = false;
		// The next slots to write, from 0.
		int CampaignSlot = 0;
		int SkirmishSlot = 0;
};

std::string Quick_Save_File_Name(AutosaveClass::KindType kind);

// The file name has three digits.
constexpr int MULTIPLAYER_SAVE_SLOTS = 1000;
std::string Multiplayer_Save_File_Name(int slot);

int Multiplayer_Save_Slot(char const * file_name);
