/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


float Audio_Perceptual_Gain(float level);
float Audio_Perceptual_Level(float gain);


// A volume that changes gradually. Adjust_Level sets an additional factor, such as for a fade, and
// Restore_Level removes it.
class AudioLevelClass
{
	public:
		AudioLevelClass(void) = default;

		void Set_Level(float target, float seconds);
		void Adjust_Level(float multiplier, float seconds);
		void Restore_Level(float seconds);

		float Advance(unsigned frames, unsigned rate);

		float Current(void) const { return(Base * Adjust); }
		float Target(void) const { return(BaseTarget * AdjustTarget); }
		bool Is_Settled(void) const { return(BaseRemaining <= 0.0f && AdjustRemaining <= 0.0f); }
		bool Adjust_Settled(void) const { return(AdjustRemaining <= 0.0f); }
		float Adjust_Remaining(void) const { return(AdjustRemaining); }

	private:
		static void Step(float & value, float target, float & remaining, float seconds);

		float Base = 1.0f;
		float BaseTarget = 1.0f;
		float BaseRemaining = 0.0f;
		float Adjust = 1.0f;
		float AdjustTarget = 1.0f;
		float AdjustRemaining = 0.0f;
};
