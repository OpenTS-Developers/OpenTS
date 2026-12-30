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

#include <cstddef>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>


class AudioSampleClass
{
	public:
		AudioSampleClass(void) = default;

		unsigned Rate = 0;
		unsigned Channels = 0;
		unsigned Frames = 0;
		std::unique_ptr<int16_t[]> Pcm;

		size_t Bytes(void) const { return((size_t)Frames * Channels * sizeof(int16_t)); }
		int16_t const * Data(void) const { return(Pcm.get()); }

		int PinCount = 0; // Only unused samples are removed from the cache.

		uint64_t Key = 0;
		uint32_t LastUse = 0;
};


class AudioAssetReaderClass
{
	public:
		virtual ~AudioAssetReaderClass(void) = default;
		virtual bool Read(char const * filename, std::vector<uint8_t> & bytes) = 0;
};


class AudioSampleCacheClass
{
	public:
		explicit AudioSampleCacheClass(size_t budget = AUDIO_CACHE_BUDGET_BYTES, size_t maxsample = AUDIO_CACHE_MAX_SAMPLE_BYTES);
		~AudioSampleCacheClass(void);

		AudioSampleCacheClass(AudioSampleCacheClass const &) = delete;
		AudioSampleCacheClass & operator=(AudioSampleCacheClass const &) = delete;

		AudioSampleClass * Acquire_Blob(void const * blob, size_t size);
		AudioSampleClass * Acquire_Named(char const * basename, AudioAssetReaderClass & reader);

		void Release(AudioSampleClass * sample);

		void Invalidate_Blob(void const * blob);

		unsigned Flush(void);

		size_t Bytes(void) const { return(TotalBytes); }
		unsigned Count(void) const { return((unsigned)Table.size()); }
		bool Is_Cached(uint64_t key) const { return(Table.find(key) != Table.end()); }

		static uint64_t Hash_Bytes(void const * data, size_t size, uint64_t seed);
		static uint64_t Hash_Name(char const * basename);

		static int const FORMAT_COUNT = 5;
		static char const * const FORMAT_EXTENSIONS[FORMAT_COUNT];

	private:
		AudioSampleClass * Find(uint64_t key);
		AudioSampleClass * Insert(uint64_t key, std::unique_ptr<AudioSampleClass> sample);
		std::unique_ptr<AudioSampleClass> Decode(void const * data, size_t size, bool audonly);
		void Evict_To_Budget(void);
		void Remove(uint64_t key);

		std::unordered_map<uint64_t, std::unique_ptr<AudioSampleClass>> Table;

		// Index into FORMAT_EXTENSIONS, or -1 if there is no usable file.
		std::unordered_map<uint64_t, int> NameFormats;

		size_t Budget; // In bytes. The samples in use can exceed it.
		size_t MaxSample;
		size_t TotalBytes = 0;
		uint32_t Clock = 0;
};
