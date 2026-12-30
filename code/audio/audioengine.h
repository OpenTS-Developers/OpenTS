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
#include "audio/audioevent.h"
#include "audio/audiohandle.h"
#include "audio/audiomixer.h"
#include "audio/audiosample.h"
#include "audio/audiostream.h"

#include <chrono>
#include <memory>

class AudioDeviceClass;


class AudioEngineClass
{
	public:
		AudioEngineClass(void);
		~AudioEngineClass(void);

		AudioEngineClass(AudioEngineClass const &) = delete;
		AudioEngineClass & operator=(AudioEngineClass const &) = delete;

		bool Init(void);
		void End(void);
		bool Is_Available(void) const { return(Available); }

		AudioHandle Play_Event(AudioEventTypeClass const & type, AudioGroupType group, float volume, float pan, bool noattack = false);

		AudioHandle Play_Sample(void const * aud, AudioGroupType group, float volume, int priority = 255);

		AudioHandle Open_Stream(char const * filename, AudioGroupType group, float volume, bool loop);

		void Stop_Stream(AudioHandle handle);

		void Set_Stream_Loop(AudioHandle handle, bool loop);

		static float Stream_Seconds(char const * filename);

		static bool Find_Named_File(char const * basename, char * filename, size_t size);

		bool Is_Sample_Playing(void const * aud) const;
		void Stop_Sample_Playing(void const * aud);
		void Set_Sample_Volume(void const * aud, float volume);
		void Release_Sample(void const * aud);

		void Set_Group_Gain(AudioGroupType group, float gain);
		float Group_Gain(AudioGroupType group) const;
		void Set_Duck(AudioGroupType group, float level, int ms);
		void Set_Master_Gain(float gain, int ms = 0);
		float Master_Gain(void) const { return(MasterGain); }
		void Set_Channels(int channels);

		void Focus_Loss(void);
		void Focus_Restore(void);

		void Stop_All(void);

		void Stop_All_Streams(void);

		void Sound_Callback(void);

		AudioEventPoolClass & Events(void) { return(Pool); }
		AudioEventPoolClass const & Events(void) const { return(Pool); }
		AudioSampleCacheClass & Samples(void) { return(Cache); }
		AudioMixerClass & Mixer_Ref(void) { return(Mixer); }
		AudioFeederClass & Feeder_Ref(void) { return(Feeder); }
		unsigned Now_Ms(void) const;

		int Acquire_Stream_Slot(AudioStreamClass ** stream);
		void Release_Stream_Slot(int slot);

		unsigned Device_Latency_Frames(void) const;

		bool Wait_Finished(AudioHandle handle, int ms);

	private:
		struct StreamSlotClass {
			AudioStreamClass Stream;
			std::unique_ptr<AudioFileStreamProducerClass> Producer;
			AudioHandle Handle;
			bool InUse = false;
			bool External = false; // From Acquire_Stream_Slot. The engine doesn't close it.
		};

		static int Random_Proc(int low, int high, void * context);
		int Free_Stream_Slot(void) const;
		void Reap_Streams(void);
		void Close_Stream(int slot);
		void Push_Level(AudioCommandType type, AudioGroupType group, float level, float ramp);

		std::unique_ptr<AudioDeviceClass> Device;
		AudioMixerClass Mixer;
		AudioFeederClass Feeder;
		AudioSampleCacheClass Cache;
		AudioEventPoolClass Pool;
		std::unique_ptr<AudioAssetReaderClass> Reader;
		std::unique_ptr<AudioClipProviderClass> Provider;
		StreamSlotClass Streams[AUDIO_MAX_STREAMS];
		float GroupGains[AUDIO_GROUP_COUNT];
		float MasterGain = 1.0f;
		std::chrono::steady_clock::time_point Epoch;
		unsigned LastDropped = 0;
		unsigned LastDropReport = 0;
		bool Available = false;
};

extern AudioEngineClass AudioEngine;
