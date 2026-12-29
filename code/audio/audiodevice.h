/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <atomic>
#include <memory>


// The device calls the render callback on a thread of its own. Open, Close and Start are called
// by the feeder thread too, when the device was lost.
class AudioDeviceClass
{
	public:
		typedef void (*RenderCallback)(void * context, float * output, unsigned frames);

		virtual ~AudioDeviceClass(void) = default;

		virtual bool Open(unsigned rate, unsigned channels, RenderCallback callback, void * context) = 0;
		virtual void Close(void) = 0;
		virtual bool Start(void) = 0;
		virtual void Stop(void) = 0;

		virtual bool Is_Open(void) const = 0;
		virtual bool Is_Running(void) const = 0;

		// True if the device stopped by itself, not after Stop.
		virtual bool Is_Lost(void) const = 0;

		virtual unsigned Rate(void) const = 0;
		virtual unsigned Channels(void) const = 0;
		virtual unsigned Period_Frames(void) const = 0;
		virtual unsigned Periods(void) const = 0;
		virtual char const * Name(void) const = 0;
};


// For tests. It has no thread, so the callback only runs when Pump is called.
class NullAudioDeviceClass : public AudioDeviceClass
{
	public:
		NullAudioDeviceClass(unsigned periodframes = 480, unsigned periods = 3);

		bool Open(unsigned rate, unsigned channels, RenderCallback callback, void * context) override;
		void Close(void) override;
		bool Start(void) override;
		void Stop(void) override;

		bool Is_Open(void) const override { return(Opened); }
		bool Is_Running(void) const override { return(Running.load(std::memory_order_acquire)); }
		bool Is_Lost(void) const override { return(Lost.load(std::memory_order_acquire)); }
		unsigned Rate(void) const override { return(RateValue); }
		unsigned Channels(void) const override { return(ChannelCount); }
		unsigned Period_Frames(void) const override { return(PeriodFrames); }
		unsigned Periods(void) const override { return(PeriodCount); }
		char const * Name(void) const override { return("Null"); }

		unsigned Pump(float * output, unsigned frames);

		void Set_Lost(bool lost);
		void Set_Unplugged(bool unplugged);

	private:
		RenderCallback Callback = nullptr;
		void * Context = nullptr;
		unsigned RateValue = 0;
		unsigned ChannelCount = 0;
		unsigned PeriodFrames;
		unsigned PeriodCount;
		bool Opened = false;
		bool Unplugged = false;
		std::atomic<bool> Running{false};
		std::atomic<bool> Lost{false};
};


std::unique_ptr<AudioDeviceClass> Audio_Create_Miniaudio_Device(void);
