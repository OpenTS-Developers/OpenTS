/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "soscomp.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>


#define AUD_FLAG_STEREO 1
#define AUD_FLAG_16BIT 2

#pragma pack(push, 1)
struct AUDHeaderType {
	uint16_t Rate;
	int32_t Size; // Without this header.
	int32_t UncompSize;
	uint8_t Flags;			// AUD_FLAG_STEREO and AUD_FLAG_16BIT.
	uint8_t Compression;	// AudCodecType.
};
static_assert(sizeof(AUDHeaderType) == 12, "the AUD header is 12 bytes on disk");

struct AUDChunkHeaderType {
	uint16_t CompSize;
	uint16_t UncompSize;
	uint32_t Magic;
};
static_assert(sizeof(AUDChunkHeaderType) == 8, "an AUD chunk header is 8 bytes on disk");
#pragma pack(pop)


enum AudCodecType : uint8_t {
	AUD_CODEC_PCM = 0,
	AUD_CODEC_WESTWOOD = 1,
	AUD_CODEC_SOS = 99
};

uint32_t const AUD_CHUNK_MAGIC = 0x0000DEAF;

// The same size as the buffer of the original.
unsigned const AUD_MAX_CHUNK_COMP_BYTES = 2048 + 50;
unsigned const AUD_MAX_CHUNK_UNCOMP_BYTES = AUD_MAX_CHUNK_COMP_BYTES * 4;


struct AudioPcmFormat {
	unsigned Rate;
	unsigned Channels;
};


bool Aud_Read_Header(void const * data, size_t size, AUDHeaderType & header);

unsigned Aud_Playback_Rate(AUDHeaderType const & header);

unsigned Aud_Channels(AUDHeaderType const & header);
unsigned Aud_Bits(AUDHeaderType const & header);
size_t Aud_Blob_Bytes(AUDHeaderType const & header);

unsigned Aud_Frame_Capacity(AUDHeaderType const & header);


// Decode all chunks in order. With SOS compression, each one depends on those before it.
class AudChunkDecoderClass
{
	public:
		AudChunkDecoderClass(void) = default;

		bool Init(AUDHeaderType const & header);
		void Rewind(void);

		unsigned Rate(void) const { return(Aud_Playback_Rate(Header)); }
		unsigned Channels(void) const { return(ChannelCount); }
		bool Is_Chunked(void) const { return(Header.Compression != AUD_CODEC_PCM); }

		unsigned Decode_Chunk(void const * payload, unsigned compsize, unsigned uncompsize, int16_t * output, unsigned capacity);

		unsigned Convert_Raw(void const * data, size_t bytes, int16_t * output, unsigned capacity);

		unsigned Max_Chunk_Frames(void) const;

	private:
		unsigned Convert(void const * native, unsigned bytes, int16_t * output, unsigned capacity) const;

		AUDHeaderType Header = {};
		SosCompressInfo Sos = {};
		unsigned ChannelCount = 0;
		unsigned BitSize = 0;
		// A decoded chunk, with 8 or 16 bits as in the file.
		unsigned char Native[AUD_MAX_CHUNK_UNCOMP_BYTES];
};


unsigned Aud_Decode(void const * data, size_t size, int16_t * output, unsigned capacity, AudioPcmFormat & format);

bool Aud_Decode_Westwood(void const * source, unsigned compsize, unsigned char * dest, unsigned uncompsize);

bool Audio_Decode_Other(void const * data, size_t size, std::vector<int16_t> & output, AudioPcmFormat & format);


class AudioByteSourceClass
{
	public:
		virtual ~AudioByteSourceClass(void) = default;

		virtual size_t Read(void * buffer, size_t bytes) = 0;
		virtual bool Seek(size_t position) = 0;
		virtual size_t Position(void) const = 0;
		virtual size_t Size(void) const = 0;
};


uint64_t Audio_Ogg_Length_Frames(AudioByteSourceClass & source);


// For WAV, OGG, FLAC and MP3 files.
class AudioOtherStreamDecoderClass
{
	public:
		AudioOtherStreamDecoderClass(void);
		~AudioOtherStreamDecoderClass(void);

		AudioOtherStreamDecoderClass(AudioOtherStreamDecoderClass const &) = delete;
		AudioOtherStreamDecoderClass & operator=(AudioOtherStreamDecoderClass const &) = delete;

		bool Open(AudioByteSourceClass & source);
		void Close(void);
		bool Is_Open(void) const { return(Data != nullptr); }

		unsigned Rate(void) const;
		unsigned Channels(void) const;

		unsigned Read(int16_t * output, unsigned frames);
		bool Rewind(void);

		uint64_t Length_Frames(void) const;

	private:
		struct DataClass;
		std::unique_ptr<DataClass> Data;
};
