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

class AudioEventTypeClass;


// Refers to a playing sound. You can keep using it after the sound has ended, but it does nothing.
class AudioHandle
{
	public:
		enum : uint32_t {
			INDEX_BITS = 8,
			GENERATION_BITS = 23,
			INDEX_MASK = (1u << INDEX_BITS) - 1,
			GENERATION_MASK = (1u << GENERATION_BITS) - 1
		};

		AudioHandle(void) = default;

		static AudioHandle Make(unsigned index, unsigned generation)
		{
			AudioHandle handle;
			handle.Value = (index & INDEX_MASK) | ((generation & GENERATION_MASK) << INDEX_BITS);
			return(handle);
		}

		static unsigned Next_Generation(unsigned generation)
		{
			generation = (generation + 1) & GENERATION_MASK;
			// Leave out 0, so that no handle looks like a null handle.
			return(generation == 0 ? 1 : generation);
		}

		static AudioHandle From_Raw(uint32_t raw)
		{
			AudioHandle handle;
			handle.Value = raw & 0x7FFFFFFFu;
			return(handle);
		}

		uint32_t Raw(void) const { return(Value); }
		bool Is_Null(void) const { return(Value == 0); }
		unsigned Index(void) const { return(Value & INDEX_MASK); }
		unsigned Generation(void) const { return((Value >> INDEX_BITS) & GENERATION_MASK); }

		void Clear(void) { Value = 0; }

		bool operator==(AudioHandle const & that) const { return(Value == that.Value); }
		bool operator!=(AudioHandle const & that) const { return(Value != that.Value); }

		bool Is_Valid(void) const;
		bool Is_Playing(void) const;
		AudioEventTypeClass const * Type(void) const;

		bool Is_Finished(void) const;

		void Retarget(float volume, float pan);
		void Set_Volume(float volume);
		void Set_Volume(float volume, int ms);
		void Set_Pan(float pan);
		void Stop(void);
		void End(void);
		void End_Looping(void);
		void Fade(int ms);

		void Cut(int ms);

		void Pause(int ms = 0);
		void Resume(int ms = 0);

	private:
		uint32_t Value = 0;
};
