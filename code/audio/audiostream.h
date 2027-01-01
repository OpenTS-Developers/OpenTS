/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "audio/audiodecode.h"
#include "audio/audiodefs.hh"
#include "audio/audioring.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <thread>
#include <vector>

class AudioDeviceClass;
class AudioMixerClass;


// A producer writes into the ring, and the mixer reads from it.
class AudioStreamClass
{
	public:
		AudioStreamClass(void) = default;

		AudioStreamClass(AudioStreamClass const &) = delete;
		AudioStreamClass & operator=(AudioStreamClass const &) = delete;

		bool Init(unsigned frames, unsigned channels, unsigned rate);

		void Reset(void);

		unsigned Rate(void) const { return(RateValue); }
		unsigned Channels(void) const { return(Ring.Channels()); }

		// Without the silence when the ring was empty.
		uint32_t Frames_Consumed(void) const { return(Ring.Frames_Consumed()); }
		uint32_t Frames_Pushed(void) const { return(Ring.Frames_Pushed()); }

		PcmRingClass Ring;
		std::atomic<bool> EndOfInput{false};	// The voice ends when the ring is empty.
		std::atomic<uint32_t> Underruns{0};		// How often the mixer found too few frames.

	private:
		unsigned RateValue = 0;
};


class AudioStreamProducerClass
{
	public:
		virtual ~AudioStreamProducerClass(void) = default;

		// Called by the feeder thread. Return false at the end of the input.
		virtual bool Fill(AudioStreamClass & stream) = 0;
		virtual void Close(void) = 0;

		// The ring has to be at least this large.
		virtual unsigned Min_Ring_Frames(void) const = 0;
};


class AudioFileStreamProducerClass : public AudioStreamProducerClass
{
	public:
		AudioFileStreamProducerClass(void) = default;
		~AudioFileStreamProducerClass(void) override;

		bool Open(std::unique_ptr<AudioByteSourceClass> source, bool loop);

		unsigned Rate(void) const { return(RateValue); }
		unsigned Channels(void) const { return(ChannelCount); }

		void Set_Loop(bool loop) { Loop.store(loop, std::memory_order_relaxed); }

		uint64_t Length_Frames(void) const;

		bool Fill(AudioStreamClass & stream) override;
		void Close(void) override;
		unsigned Min_Ring_Frames(void) const override;

	private:
		bool Fill_Aud(AudioStreamClass & stream);
		bool Fill_Other(AudioStreamClass & stream);
		bool Rewind(void);

		std::unique_ptr<AudioByteSourceClass> Source;
		std::atomic<bool> Loop{false};
		bool IsAud = false;
		bool Ended = false;
		AUDHeaderType Header = {};
		AudChunkDecoderClass Aud;
		size_t DataStart = 0;
		size_t DataRemaining = 0;
		AudioOtherStreamDecoderClass Other;
		std::vector<uint8_t> Compressed;
		std::vector<int16_t> Pcm;
		unsigned RateValue = 0;
		unsigned ChannelCount = 0;
};


// For input that you write yourself with Push. The feeder thread does nothing here.
class AudioPushStreamProducerClass : public AudioStreamProducerClass
{
	public:
		AudioPushStreamProducerClass(void) = default;

		bool Open(AudioStreamClass & stream);

		unsigned Push(void const * pcm, unsigned bytes, bool eightbit);
		unsigned Free_Frames(void) const;

		void Mark_End(void);

		bool Fill(AudioStreamClass & stream) override;
		void Close(void) override;
		unsigned Min_Ring_Frames(void) const override { return(1); }

	private:
		AudioStreamClass * Stream = nullptr;
		std::vector<int16_t> Staging;
};


// Has a thread that fills the streams and opens the output device again after it was lost.
class AudioFeederClass
{
	public:
		AudioFeederClass(void) = default;
		~AudioFeederClass(void);

		AudioFeederClass(AudioFeederClass const &) = delete;
		AudioFeederClass & operator=(AudioFeederClass const &) = delete;

		bool Setup(AudioMixerClass * mixer, AudioDeviceClass * device);
		bool Start(void);
		void Stop(void);
		bool Is_Running(void) const { return(Running.load(std::memory_order_acquire)); }

		bool Attach(unsigned slot, AudioStreamClass * stream, AudioStreamProducerClass * producer);
		void Detach(unsigned slot);
		bool Is_Attached(unsigned slot) const;

		bool Is_Recovering(void) const { return(Recovering.load(std::memory_order_acquire)); }
		unsigned Passes(void) const { return(PassCount.load(std::memory_order_relaxed)); }

		void Service(void);

		void Set_Recovery_Timing(unsigned retry_ms, unsigned reopen_ms);

	private:
		enum SlotState { SLOT_IDLE, SLOT_ACTIVE, SLOT_CLOSING };

		struct SlotClass {
			std::atomic<int> State{SLOT_IDLE};
			AudioStreamClass * Stream = nullptr;
			AudioStreamProducerClass * Producer = nullptr;
		};

		void Run(void);
		void Service_Streams(void);
		void Service_Device(void);

		SlotClass Slots[AUDIO_MAX_STREAMS];
		std::thread Thread;
		std::atomic<bool> Exit{false};
		std::atomic<bool> Running{false};
		std::atomic<bool> Recovering{false};
		std::atomic<unsigned> PassCount{0};
		AudioMixerClass * Mixer = nullptr;
		AudioDeviceClass * Device = nullptr;
		std::unique_ptr<float[]> Scratch;
		unsigned RetryMs = AUDIO_DEVICE_RETRY_MS;
		unsigned ReopenMs = AUDIO_DEVICE_REOPEN_MS;
		std::chrono::steady_clock::time_point LastPump;
		std::chrono::steady_clock::time_point LostSince;
		std::chrono::steady_clock::time_point LastRetry;
};
