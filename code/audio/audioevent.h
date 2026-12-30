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
#include "audio/audiohandle.h"
#include "audio/audiovoice.h"

#include <cstdint>

class AudioMixerClass;
class AudioSampleClass;
class AudioStreamClass;


class AudioEventTypeClass
{
	public:
		char Name[32] = {};
		// The attack sounds come first, then the body, then the decay sounds.
		char Sounds[AUDIO_MAX_SOUNDS][32] = {};
		unsigned SoundCount = 0;

		int Priority = 10;		// 0 to 255.
		float Volume = 1.0f;	// 0 to 1.
		float MinVolume = 0.0f;	// 0 to 1.
		int Range = 28;			// In cells.
		int Limit = 3;			// How many can play at the same time. 0 is no limit.
		int Loop = 0;			// How often it plays with SOUND_CONTROL_LOOP. 0 is endless.
		int DelayMin = 0;		// In milliseconds.
		int DelayMax = 0;
		int FShiftMin = 0; // Pitch, in percent.
		int FShiftMax = 0;
		int VShiftMin = 0; // Volume, in percent.
		int VShiftMax = 0;
		int AttackCount = 0;
		int DecayCount = 0;
		unsigned Type = SOUND_TYPE_SCREEN;
		unsigned Control = SOUND_CONTROL_NONE;
		AudioGroupType Group = AUDIO_GROUP_SFX;

		mutable int LiveCount = 0;
		mutable unsigned SequentialIndex = 0;

		bool Never_Ends(void) const { return((Control & SOUND_CONTROL_LOOP) != 0 && Loop == 0); }
		bool Has_Delay(void) const { return(DelayMax > 0); }

		// If there are too few sounds for an attack and a decay, all of them belong to the body.
		unsigned Body_Start(void) const
		{
			unsigned attack = (AttackCount > 0) ? (unsigned)AttackCount : 0;
			unsigned decay = (DecayCount > 0) ? (unsigned)DecayCount : 0;
			return(attack + decay < SoundCount ? attack : 0);
		}

		unsigned Body_Count(void) const
		{
			unsigned attack = (AttackCount > 0) ? (unsigned)AttackCount : 0;
			unsigned decay = (DecayCount > 0) ? (unsigned)DecayCount : 0;
			return(attack + decay < SoundCount ? SoundCount - attack - decay : SoundCount);
		}
};


class AudioClipProviderClass
{
	public:
		virtual ~AudioClipProviderClass(void) = default;

		virtual AudioSampleClass * Acquire(AudioEventTypeClass const & type, unsigned sound) = 0;
		virtual void Release(AudioSampleClass * clip) = 0;
};


// low and high are possible results too.
typedef int (*AudioRandomProc)(int low, int high, void * context);


enum AudioEventState {
	AUDIO_EVENT_FREE,
	AUDIO_EVENT_PENDING,	// Waits for its delay or for a free voice.
	AUDIO_EVENT_PLAYING,
	AUDIO_EVENT_GAP,		// Waits for the next repeat.
	AUDIO_EVENT_DONE
};


class AudioEventPoolClass
{
	public:
		AudioEventPoolClass(void) = default;
		~AudioEventPoolClass(void);

		AudioEventPoolClass(AudioEventPoolClass const &) = delete;
		AudioEventPoolClass & operator=(AudioEventPoolClass const &) = delete;

		bool Init(AudioMixerClass * mixer, AudioClipProviderClass * clips);

		void Shutdown(void);

		void Set_Random(AudioRandomProc proc, void * context);

		void Set_Budget(int channels);
		int Budget(void) const { return(BudgetValue); }

		AudioHandle Start(AudioEventTypeClass const & type, AudioGroupType group, float volume, float pan, bool noattack = false);

		AudioHandle Start_Sample(AudioSampleClass * clip, AudioGroupType group, float volume, int priority, void const * tag);

		AudioHandle Start_Stream(AudioStreamClass * stream, AudioGroupType group, float volume, float pan);

		void Service(unsigned now);

		bool Is_Valid(AudioHandle handle) const;
		bool Is_Playing(AudioHandle handle) const;

		bool Is_Finished(AudioHandle handle) const;
		AudioEventTypeClass const * Type(AudioHandle handle) const;
		AudioEventState State(AudioHandle handle) const;

		void Retarget(AudioHandle handle, float volume, float pan);
		void Set_Volume(AudioHandle handle, float volume);
		void Set_Volume(AudioHandle handle, float volume, int ms);
		void Set_Pan(AudioHandle handle, float pan);
		void Stop(AudioHandle handle);
		void End(AudioHandle handle);
		void End_Looping(AudioHandle handle);
		void Fade(AudioHandle handle, int ms);

		void Cut(AudioHandle handle, int ms);

		void Pause(AudioHandle handle, int ms = 0);
		void Resume(AudioHandle handle, int ms = 0);

		bool Is_Tag_Playing(void const * tag) const;
		void Stop_Tag(void const * tag);
		void Set_Tag_Volume(void const * tag, float volume);

		void Stop_All(void);
		void Stop_Group(AudioGroupType group, int fadems);

		unsigned Live_Count(void) const;
		unsigned Live_Count(AudioEventTypeClass const & type) const;
		unsigned Effects_In_Use(void) const;

		bool Get_Sequence(AudioHandle handle, AudioSequenceClass & sequence) const;

	private:
		struct EventClass;

		EventClass * Lookup(AudioHandle handle);
		EventClass const * Lookup(AudioHandle handle) const;
		EventClass * Allocate(void);
		int Random(int low, int high);
		float Current_Level(EventClass const & event) const;
		bool Push_Level(EventClass & event, float ramp);
		bool Push_Pan(EventClass & event, float ramp);
		void Send_Volume(EventClass & event, float volume, float ramp);
		void Send_Pan(EventClass & event, float pan, float ramp);
		bool Enforce_Limit(EventClass & event);
		bool Acquire_Voice(EventClass & event);
		bool Issue(EventClass & event, bool attack, bool body, bool decay);
		bool Try_Start(EventClass & event);
		void Release_Voice(EventClass & event);
		void Release_Pins(EventClass & event);
		void Reap_Voices(unsigned now);
		void Kill(EventClass & event, float fade);
		void Finish(EventClass & event);
		AudioSampleClass * Pin(EventClass & event, unsigned sound);

		enum { DEFAULT_BUDGET = 16 };

		EventClass * Events = nullptr;
		uint32_t VoiceGenerations[AUDIO_MAX_VOICES] = {};
		AudioMixerClass * Mixer = nullptr;
		AudioClipProviderClass * Clips = nullptr;
		AudioRandomProc RandomProc = nullptr;
		void * RandomContext = nullptr;
		unsigned Seed = 0x1234567u;
		int BudgetValue = DEFAULT_BUDGET;
		unsigned LastNow = 0;
		unsigned StartOrder = 0;
		bool Ready = false;
};
