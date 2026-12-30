/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "audio/audioengine.h"

#include "audio/audiodecode.h"
#include "audio/audiodevice.h"
#include "_rand.h"
#include "ccfile.h"
#include "dbgprint.h"
#include "random.h"

#include <algorithm>
#include <cstring>
#include <string>
#include <thread>

namespace {

int const STREAM_STOP_WAIT_MS = 250;

unsigned const DROP_REPORT_MS = 1000;

// A day. Only a damaged file is longer.
double const MAX_STREAM_SECONDS = 86400.0;


class CCFileByteSourceClass : public AudioByteSourceClass
{
	public:
		explicit CCFileByteSourceClass(char const * filename) :
			File(filename),
			Cursor(0),
			Length(0),
			Opened(false)
		{
			if (File.Is_Available() && File.Open(FileClass::READ)) {
				Opened = true;
				int size = File.Size();
				Length = size > 0 ? (size_t)size : 0;
			}
		}

		~CCFileByteSourceClass(void) override
		{
			if (Opened) {
				File.Close();
			}
		}

		bool Is_Open(void) const { return(Opened); }

		size_t Read(void * buffer, size_t bytes) override
		{
			if (!Opened || bytes == 0) {
				return(0);
			}
			int got = File.Read(buffer, (int)bytes);
			if (got < 0) {
				got = 0;
			}
			Cursor += (size_t)got;
			return((size_t)got);
		}

		bool Seek(size_t position) override
		{
			if (!Opened || position > Length) {
				return(false);
			}
			if (File.Seek((int)position, SEEK_SET) != (int)position) {
				return(false);
			}
			Cursor = position;
			return(true);
		}

		size_t Position(void) const override { return(Cursor); }
		size_t Size(void) const override { return(Length); }

	private:
		CCFileClass File;
		size_t Cursor;
		size_t Length;
		bool Opened;
};


class CCFileReaderClass : public AudioAssetReaderClass
{
	public:
		bool Read(char const * filename, std::vector<uint8_t> & bytes) override
		{
			CCFileClass file(filename);
			if (!file.Is_Available() || !file.Open(FileClass::READ)) {
				return(false);
			}
			int size = file.Size();
			bool ok = false;
			if (size > 0) {
				bytes.resize((size_t)size);
				ok = file.Read(bytes.data(), size) == size;
			}
			file.Close();
			return(ok);
		}
};


class CacheProviderClass : public AudioClipProviderClass
{
	public:
		CacheProviderClass(AudioSampleCacheClass & cache, AudioAssetReaderClass & reader) : Cache(cache), Reader(reader) {}

		AudioSampleClass * Acquire(AudioEventTypeClass const & type, unsigned sound) override
		{
			if (sound >= type.SoundCount || type.Sounds[sound][0] == '\0') {
				return(nullptr);
			}
			return(Cache.Acquire_Named(type.Sounds[sound], Reader));
		}

		void Release(AudioSampleClass * clip) override
		{
			Cache.Release(clip);
		}

	private:
		AudioSampleCacheClass & Cache;
		AudioAssetReaderClass & Reader;
};

} // namespace


AudioEngineClass::AudioEngineClass(void)
{
	for (int i = 0; i < AUDIO_GROUP_COUNT; i++) {
		GroupGains[i] = 1.0f;
	}
}


AudioEngineClass::~AudioEngineClass(void)
{
	End();
}


int AudioEngineClass::Random_Proc(int low, int high, void *)
{
	// Sounds differ between players, so they must not use the random numbers of the simulation.
	return(NonCriticalRandomNumber(low, high));
}


unsigned AudioEngineClass::Now_Ms(void) const
{
	auto elapsed = std::chrono::steady_clock::now() - Epoch;
	return((unsigned)std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count());
}


bool AudioEngineClass::Init(void)
{
	if (Available) {
		return(true);
	}
	Epoch = std::chrono::steady_clock::now();

	if (!Mixer.Init(AUDIO_MIX_RATE, AUDIO_MIX_CHANNELS)) {
		DebugString("Audio: mixer init failed\n");
		return(false);
	}

	Device = Audio_Create_Miniaudio_Device();
	if (Device == nullptr || !Device->Open(AUDIO_MIX_RATE, AUDIO_MIX_CHANNELS, AudioMixerClass::Render_Callback, &Mixer) || !Device->Start()) {
		DebugString("Audio: no output device, sound disabled\n");
		if (Device != nullptr) {
			Device->Close();
			Device.reset();
		}
		Mixer.Shutdown();
		return(false);
	}

	Reader.reset(new CCFileReaderClass());
	Provider.reset(new CacheProviderClass(Cache, *Reader));
	if (!Pool.Init(&Mixer, Provider.get())) {
		DebugString("Audio: event pool init failed\n");
		Device->Stop();
		Device->Close();
		Device.reset();
		Mixer.Shutdown();
		Provider.reset();
		Reader.reset();
		return(false);
	}
	Pool.Set_Random(Random_Proc, nullptr);

	Feeder.Setup(&Mixer, Device.get());
	Feeder.Start();

	LastDropped = 0;
	LastDropReport = 0;
	Available = true;

	for (int i = 0; i < AUDIO_GROUP_COUNT; i++) {
		// The volumes can be set before Init, so send them now.
		Push_Level(AudioCommandType::GROUP_SET_GAIN, (AudioGroupType)i, GroupGains[i], 0.0f);
	}
	Push_Level(AudioCommandType::MASTER_SET_GAIN, AUDIO_GROUP_SFX, MasterGain, 0.0f);

	DebugString("Audio: %s, %u Hz, %u x %u frames\n", Device->Name(), Device->Rate(), Device->Periods(), Device->Period_Frames());
	return(true);
}


void AudioEngineClass::End(void)
{
	if (!Available && Device == nullptr) {
		return;
	}
	Available = false;

	// Stop the rendering first. It uses the data of the pool and the streams.
	Feeder.Stop();
	if (Device != nullptr) {
		Device->Stop();
	}
	Pool.Shutdown();
	for (int i = 0; i < AUDIO_MAX_STREAMS; i++) {
		Streams[i].Producer.reset();
		Streams[i].Handle.Clear();
		Streams[i].InUse = false;
		Streams[i].External = false;
	}
	if (Device != nullptr) {
		Device->Close();
		Device.reset();
	}
	Mixer.Shutdown();
	Cache.Flush();
	Provider.reset();
	Reader.reset();
}


AudioHandle AudioEngineClass::Play_Event(AudioEventTypeClass const & type, AudioGroupType group, float volume, float pan, bool noattack)
{
	if (!Available) {
		return(AudioHandle());
	}
	return(Pool.Start(type, group, volume, pan, noattack));
}


/// <summary>
/// Pass a complete AUD file in memory. You can delete it afterwards, but Stop_Sample_Playing,
/// Is_Sample_Playing and Release_Sample expect its address.
/// </summary>
AudioHandle AudioEngineClass::Play_Sample(void const * aud, AudioGroupType group, float volume, int priority)
{
	if (!Available || aud == nullptr) {
		return(AudioHandle());
	}
	AudioSampleClass * clip = Cache.Acquire_Blob(aud, 0);
	if (clip == nullptr) {
		return(AudioHandle());
	}
	return(Pool.Start_Sample(clip, group, volume, priority, aud));
}


int AudioEngineClass::Free_Stream_Slot(void) const
{
	for (int i = 0; i < AUDIO_MAX_STREAMS; i++) {
		if (!Streams[i].InUse) {
			return(i);
		}
	}
	return(-1);
}


/// <summary>
/// Plays a file without loading all of it. Returns a null handle if the file can't be played or all
/// streams are in use.
/// </summary>
AudioHandle AudioEngineClass::Open_Stream(char const * filename, AudioGroupType group, float volume, bool loop)
{
	if (!Available || filename == nullptr) {
		return(AudioHandle());
	}
	int slot = Free_Stream_Slot();
	if (slot < 0) {
		DebugString("Audio: no free stream for %s\n", filename);
		return(AudioHandle());
	}

	std::unique_ptr<CCFileByteSourceClass> source(new CCFileByteSourceClass(filename));
	if (!source->Is_Open()) {
		return(AudioHandle());
	}
	std::unique_ptr<AudioFileStreamProducerClass> producer(new AudioFileStreamProducerClass());
	if (!producer->Open(std::move(source), loop)) {
		DebugString("Audio: cannot decode %s\n", filename);
		return(AudioHandle());
	}

	StreamSlotClass & s = Streams[slot];
	unsigned frames = (unsigned)((float)producer->Rate() * AUDIO_FILE_STREAM_SECONDS);
	if (frames < producer->Min_Ring_Frames()) {
		frames = producer->Min_Ring_Frames();
	}
	if (!s.Stream.Init(frames, producer->Channels(), producer->Rate())) {
		return(AudioHandle());
	}
	s.Stream.Reset();

	// Fill it once now, so that the sound starts without a gap.
	producer->Fill(s.Stream);

	if (!Feeder.Attach(slot, &s.Stream, producer.get())) {
		producer->Close();
		return(AudioHandle());
	}
	AudioHandle handle = Pool.Start_Stream(&s.Stream, group, volume, 0.0f);
	if (handle.Is_Null()) {
		Feeder.Detach(slot);
		return(AudioHandle());
	}
	s.Producer = std::move(producer);
	s.Handle = handle;
	s.InUse = true;
	return(handle);
}


/// <summary>
/// Closes the file immediately. After AudioHandle::Stop, it stays open for a moment.
/// </summary>
void AudioEngineClass::Stop_Stream(AudioHandle handle)
{
	if (!Available || handle.Is_Null()) {
		return;
	}
	Pool.Cut(handle, 0);
	for (int i = 0; i < AUDIO_MAX_STREAMS; i++) {
		StreamSlotClass & s = Streams[i];
		if (!s.InUse || s.External || s.Handle != handle) {
			continue;
		}

		Feeder.Detach((unsigned)i);
		s.Producer.reset();
		// If the stop command was lost, the voice still ends here.
		s.Stream.EndOfInput.store(true, std::memory_order_release);
		// The voice can still be reading the stream. Reap_Streams closes it later.
		if (Pool.Is_Finished(handle)) {
			Close_Stream(i);
		}
	}
}


/// <summary>
/// Has no effect if the file has already been read to its end.
/// </summary>
void AudioEngineClass::Set_Stream_Loop(AudioHandle handle, bool loop)
{
	if (!Available || handle.Is_Null()) {
		return;
	}
	for (int i = 0; i < AUDIO_MAX_STREAMS; i++) {
		StreamSlotClass & s = Streams[i];
		if (s.InUse && !s.External && s.Handle == handle && s.Producer != nullptr) {
			s.Producer->Set_Loop(loop);
		}
	}
}


/// <summary>
/// Opens the file, so this is slow. Returns 0 if the length can't be found.
/// </summary>
float AudioEngineClass::Stream_Seconds(char const * filename)
{
	if (filename == nullptr || filename[0] == '\0') {
		return(0.0f);
	}
	std::unique_ptr<CCFileByteSourceClass> source(new CCFileByteSourceClass(filename));
	if (!source->Is_Open()) {
		return(0.0f);
	}
	AudioFileStreamProducerClass producer;
	if (!producer.Open(std::move(source), false) || producer.Rate() == 0) {
		return(0.0f);
	}
	uint64_t frames = producer.Length_Frames();
	if (frames == 0) {
		// miniaudio doesn't know the length of Ogg Vorbis files.
		CCFileByteSourceClass tail(filename);
		if (tail.Is_Open()) {
			frames = Audio_Ogg_Length_Frames(tail);
		}
	}
	double seconds = (double)frames / (double)producer.Rate();
	return(seconds <= MAX_STREAM_SECONDS ? (float)seconds : 0.0f);
}


/// <summary>
/// Pass the name without an extension. The result is the first file that can be played.
/// </summary>
bool AudioEngineClass::Find_Named_File(char const * basename, char * filename, size_t size)
{
	if (filename == nullptr || size == 0) {
		return(false);
	}
	filename[0] = '\0';
	if (basename == nullptr || basename[0] == '\0') {
		return(false);
	}
	for (int format = 0; format < AudioSampleCacheClass::FORMAT_COUNT; format++) {
		std::string name(basename);
		name += AudioSampleCacheClass::FORMAT_EXTENSIONS[format];
		if (name.size() >= size) {
			continue;
		}
		std::unique_ptr<CCFileByteSourceClass> source(new CCFileByteSourceClass(name.c_str()));
		AudioFileStreamProducerClass producer;
		if (source->Is_Open() && producer.Open(std::move(source), false)) {
			std::memcpy(filename, name.c_str(), name.size() + 1);
			return(true);
		}
	}
	return(false);
}


void AudioEngineClass::Close_Stream(int slot)
{
	StreamSlotClass & s = Streams[slot];
	Feeder.Detach((unsigned)slot);
	s.Producer.reset();
	s.Handle.Clear();
	s.InUse = false;
}


void AudioEngineClass::Reap_Streams(void)
{
	for (int i = 0; i < AUDIO_MAX_STREAMS; i++) {
		if (Streams[i].InUse && !Streams[i].External && Pool.Is_Finished(Streams[i].Handle)) {
			Close_Stream(i);
		}
	}
}


/// <summary>
/// For a stream that you fill yourself. Returns -1 if none is free. Call Release_Stream_Slot at the
/// end.
/// </summary>
int AudioEngineClass::Acquire_Stream_Slot(AudioStreamClass ** stream)
{
	if (!Available || stream == nullptr) {
		return(-1);
	}
	int slot = Free_Stream_Slot();
	if (slot < 0) {
		return(-1);
	}
	Streams[slot].InUse = true;
	Streams[slot].External = true;
	*stream = &Streams[slot].Stream;
	return(slot);
}


void AudioEngineClass::Release_Stream_Slot(int slot)
{
	if (slot < 0 || slot >= AUDIO_MAX_STREAMS || !Streams[slot].External) {
		return;
	}
	Streams[slot].External = false;
	Streams[slot].InUse = false;
	Streams[slot].Handle.Clear();
}


unsigned AudioEngineClass::Device_Latency_Frames(void) const
{
	if (Device == nullptr || Device->Periods() == 0) {
		return(0);
	}
	return(Device->Period_Frames() * (Device->Periods() - 1));
}


/// <summary>
/// Stops the game until the sound has ended. Returns false if it takes longer.
/// </summary>
bool AudioEngineClass::Wait_Finished(AudioHandle handle, int ms)
{
	if (!Available) {
		return(true);
	}
	unsigned start = Now_Ms();
	for (;;) {
		Pool.Service(Now_Ms());
		if (Pool.Is_Finished(handle)) {
			return(true);
		}
		if (Now_Ms() - start > (unsigned)ms) {
			return(false);
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}


bool AudioEngineClass::Is_Sample_Playing(void const * aud) const
{
	return(Available && Pool.Is_Tag_Playing(aud));
}


void AudioEngineClass::Stop_Sample_Playing(void const * aud)
{
	if (Available) {
		Pool.Stop_Tag(aud);
	}
}


void AudioEngineClass::Set_Sample_Volume(void const * aud, float volume)
{
	if (Available) {
		Pool.Set_Tag_Volume(aud, volume);
	}
}


/// <summary>
/// Removes this sample from the cache, and all others from Play_Sample that aren't playing.
/// </summary>
void AudioEngineClass::Release_Sample(void const * aud)
{
	if (Available) {
		Cache.Invalidate_Blob(aud);
	}
}


void AudioEngineClass::Push_Level(AudioCommandType type, AudioGroupType group, float level, float ramp)
{
	AudioCommand command = {};
	command.Type = type;
	command.Group = (uint8_t)group;
	command.A = level;
	command.B = ramp;
	Mixer.Push(command);
}


/// <summary>
/// You can call this before Init.
/// </summary>
void AudioEngineClass::Set_Group_Gain(AudioGroupType group, float gain)
{
	if (group >= AUDIO_GROUP_COUNT) {
		return;
	}
	if (gain < 0.0f) gain = 0.0f;
	if (gain > 1.0f) gain = 1.0f;
	GroupGains[group] = gain;
	if (Available) {
		Push_Level(AudioCommandType::GROUP_SET_GAIN, group, gain, AUDIO_RETARGET_RAMP_SECONDS);
	}
}


float AudioEngineClass::Group_Gain(AudioGroupType group) const
{
	return(group < AUDIO_GROUP_COUNT ? GroupGains[group] : 0.0f);
}


/// <summary>
/// Multiplies the volume of the group until you set it back to 1.
/// </summary>
void AudioEngineClass::Set_Duck(AudioGroupType group, float level, int ms)
{
	if (!Available || group >= AUDIO_GROUP_COUNT) {
		return;
	}
	if (level < 0.0f) level = 0.0f;
	if (level > 1.0f) level = 1.0f;
	Push_Level(AudioCommandType::GROUP_SET_DUCK, group, level, ms > 0 ? (float)ms / 1000.0f : AUDIO_DUCK_RAMP_SECONDS);
}


void AudioEngineClass::Set_Master_Gain(float gain, int ms)
{
	if (gain < 0.0f) gain = 0.0f;
	if (gain > 1.0f) gain = 1.0f;
	MasterGain = gain;
	if (Available) {
		Push_Level(AudioCommandType::MASTER_SET_GAIN, AUDIO_GROUP_SFX, gain, ms > 0 ? (float)ms / 1000.0f : 0.0f);
	}
}


/// <summary>
/// Sets how many sound effects can play at the same time. Music, speech and movies don't count.
/// </summary>
void AudioEngineClass::Set_Channels(int channels)
{
	Pool.Set_Budget(channels);
}


/// <summary>
/// Pauses all sounds until Focus_Restore.
/// </summary>
void AudioEngineClass::Focus_Loss(void)
{
	Mixer.Set_Pause_All(true);
}


void AudioEngineClass::Focus_Restore(void)
{
	Mixer.Set_Pause_All(false);
}


void AudioEngineClass::Stop_All(void)
{
	if (Available) {
		Pool.Stop_All();
	}
}


/// <summary>
/// Waits until the files are closed. Movies continue.
/// </summary>
void AudioEngineClass::Stop_All_Streams(void)
{
	if (!Available) {
		return;
	}
	unsigned start = Now_Ms();
	for (int i = 0; i < AUDIO_MAX_STREAMS; i++) {
		if (Streams[i].InUse && !Streams[i].External) {
			Pool.Stop(Streams[i].Handle);
		}
	}
	for (int i = 0; i < AUDIO_MAX_STREAMS; i++) {
		if (!Streams[i].InUse || Streams[i].External) {
			continue;
		}
		int left = STREAM_STOP_WAIT_MS - (int)(Now_Ms() - start);
		if (!Wait_Finished(Streams[i].Handle, std::max(left, 0))) {
			DebugString("Audio: stream %d did not stop in time\n", i);
		}
		Close_Stream(i);
	}
}


/// <summary>
/// Call this regularly. Loops with a delay and queued sounds only continue here.
/// </summary>
void AudioEngineClass::Sound_Callback(void)
{
	if (!Available) {
		return;
	}
	unsigned now = Now_Ms();
	Pool.Service(now);
	Reap_Streams();

	unsigned dropped = Mixer.Dropped_Commands();
	if (dropped != LastDropped && now - LastDropReport >= DROP_REPORT_MS) {
		DebugString("Audio: %u commands dropped\n", dropped - LastDropped);
		LastDropped = dropped;
		LastDropReport = now;
	}
}


/// <summary>
/// False as soon as the sound was stopped, even if it is still fading out. See Is_Finished.
/// </summary>
bool AudioHandle::Is_Valid(void) const
{
	return(AudioEngine.Events().Is_Valid(*this));
}


bool AudioHandle::Is_Playing(void) const
{
	return(AudioEngine.Events().Is_Playing(*this));
}


/// <summary>
/// True when the sound has faded out completely, and for a null handle.
/// </summary>
bool AudioHandle::Is_Finished(void) const
{
	return(AudioEngine.Events().Is_Finished(*this));
}


AudioEventTypeClass const * AudioHandle::Type(void) const
{
	return(AudioEngine.Events().Type(*this));
}


void AudioHandle::Retarget(float volume, float pan)
{
	AudioEngine.Events().Retarget(*this, volume, pan);
}


void AudioHandle::Set_Volume(float volume)
{
	AudioEngine.Events().Set_Volume(*this, volume);
}


void AudioHandle::Set_Volume(float volume, int ms)
{
	AudioEngine.Events().Set_Volume(*this, volume, ms);
}


void AudioHandle::Set_Pan(float pan)
{
	AudioEngine.Events().Set_Pan(*this, pan);
}


/// <summary>
/// Skips the decay sound. Call End if it should be heard.
/// </summary>
void AudioHandle::Stop(void)
{
	AudioEngine.Events().Stop(*this);
}


/// <summary>
/// Fades out quickly and plays the decay sound.
/// </summary>
void AudioHandle::End(void)
{
	AudioEngine.Events().End(*this);
}


/// <summary>
/// Finishes the current repeat and plays the decay sound. Does nothing if the sound doesn't loop.
/// </summary>
void AudioHandle::End_Looping(void)
{
	AudioEngine.Events().End_Looping(*this);
}


/// <summary>
/// Fades the sound out and stops it. The handle is no longer valid after this.
/// </summary>
void AudioHandle::Fade(int ms)
{
	AudioEngine.Events().Fade(*this, ms);
}


/// <summary>
/// Like Fade, but it can shorten a fade that is already running.
/// </summary>
void AudioHandle::Cut(int ms)
{
	AudioEngine.Events().Cut(*this, ms);
}


void AudioHandle::Pause(int ms)
{
	AudioEngine.Events().Pause(*this, ms);
}


void AudioHandle::Resume(int ms)
{
	AudioEngine.Events().Resume(*this, ms);
}
