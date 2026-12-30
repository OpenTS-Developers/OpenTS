/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "audio/audiodefs.hh"
#include "audio/audiovoice.h"

#include <atomic>
#include <memory>


class AudioMixerClass
{
	public:
		AudioMixerClass(void);
		~AudioMixerClass(void);

		AudioMixerClass(AudioMixerClass const &) = delete;
		AudioMixerClass & operator=(AudioMixerClass const &) = delete;

		bool Init(unsigned rate, unsigned channels);
		void Shutdown(void);
		bool Is_Ready(void) const { return(Ready); }

		unsigned Rate(void) const { return(MixRate); }
		unsigned Channels(void) const { return(MixChannels); }

		bool Allocate_Voice(unsigned slot);
		void Free_Voice(unsigned slot);
		AudioVoiceState Voice_State(unsigned slot) const;
		bool Push(AudioCommand const & command);
		unsigned Dropped_Commands(void) const { return(Dropped.load(std::memory_order_relaxed)); }

		void Set_Pause_All(bool paused);

		void Render(float * output, unsigned frames);
		static void Render_Callback(void * context, float * output, unsigned frames);

		bool Acquire_Render_Token(void);
		void Release_Render_Token(void);

	private:
		struct StateClass;
		friend struct StateClass;

		std::unique_ptr<StateClass> State;
		std::atomic<int> RenderOwner{0}; // 1 while a thread renders.
		std::atomic<bool> PauseAll{false};
		std::atomic<unsigned> Dropped{0};
		unsigned MixRate = 0;
		unsigned MixChannels = 0;
		bool Ready = false;
};
