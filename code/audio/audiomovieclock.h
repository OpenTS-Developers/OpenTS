/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <cstdint>


// The time in a movie. The picture has to match the sound, so this follows what has been played.
class AudioMovieClockClass
{
	public:
		AudioMovieClockClass(void) { Reset(1, 1, 0, 60); }

		// latencyframes is the delay of the device. tickrate is the number of ticks per second.
		void Reset(unsigned rate, unsigned blockframes, unsigned latencyframes, unsigned tickrate)
		{
			Rate = rate > 0 ? rate : 1;
			BlockFrames = blockframes;
			Latency = latencyframes;
			TickRate = tickrate;
			LastPosition = 0;
			LastWall = 0;
			TickCount = 0;
			PauseAdjust = 0;
			Paused = false;
		}

		// consumed is the position of the mixer. repeated is the number of blocks that the movie
		// played twice because the next one wasn't ready.
		unsigned long Ticks(uint32_t consumed, unsigned repeated, unsigned long wall)
		{
			if (Paused) {
				return(TickCount);
			}
			unsigned long t = wall - PauseAdjust;
			uint32_t behind = Latency + repeated * BlockFrames;
			uint32_t heard = consumed > behind ? consumed - behind : 0;

			// The position hasn't changed since the last call, so use the real time.
			if (heard > 0 && heard <= LastPosition) {
				if (t > LastWall) {
					TickCount += t - LastWall;
					LastWall = t;
				}
			} else {
				LastPosition = heard;
				LastWall = t;
				TickCount = (unsigned long)((uint64_t)heard * TickRate / Rate);
			}
			return(TickCount);
		}

		void Pause(void) { Paused = true; }

		void Resume(unsigned long wall)
		{
			if (Paused) {
				PauseAdjust = wall - LastWall;
				Paused = false;
			}
		}

		bool Is_Paused(void) const { return(Paused); }
		unsigned long Pause_Adjust(void) const { return(PauseAdjust); }

	private:
		unsigned Rate;
		unsigned BlockFrames;
		unsigned Latency;
		unsigned TickRate;
		uint32_t LastPosition;
		unsigned long LastWall;
		unsigned long TickCount;
		unsigned long PauseAdjust;
		bool Paused;
};
