/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#include "audio/audiodecode.h"

#include "miniaudio.h"

#include <cstring>


/// <summary>
/// Returns false if we can't play the file. Pass 0 if you don't know its size.
/// </summary>
bool Aud_Read_Header(void const * data, size_t size, AUDHeaderType & header)
{
	if (data == nullptr || (size != 0 && size < sizeof(AUDHeaderType))) {
		return(false);
	}
	std::memcpy(&header, data, sizeof(header));

	if (header.Rate == 0 || header.Size <= 0) {
		return(false);
	}
	if ((header.Flags & ~(AUD_FLAG_STEREO | AUD_FLAG_16BIT)) != 0) {
		return(false);
	}
	if (header.Compression != AUD_CODEC_PCM && header.Compression != AUD_CODEC_WESTWOOD && header.Compression != AUD_CODEC_SOS) {
		return(false);
	}
	if (header.Compression == AUD_CODEC_WESTWOOD && (header.Flags & AUD_FLAG_16BIT) != 0) {
		return(false);
	}
	if (size != 0 && Aud_Blob_Bytes(header) > size) {
		return(false);
	}
	return(true);
}


unsigned Aud_Playback_Rate(AUDHeaderType const & header)
{
	// The original treats all rates around 22050 as 22050.
	if (header.Rate < 24000 && header.Rate > 20000) {
		return(22050);
	}
	return(header.Rate);
}


unsigned Aud_Channels(AUDHeaderType const & header)
{
	return((header.Flags & AUD_FLAG_STEREO) ? 2 : 1);
}


unsigned Aud_Bits(AUDHeaderType const & header)
{
	return((header.Flags & AUD_FLAG_16BIT) ? 16 : 8);
}


size_t Aud_Blob_Bytes(AUDHeaderType const & header)
{
	return(sizeof(AUDHeaderType) + (size_t)header.Size);
}


/// <summary>
/// The file can have fewer frames, but not more.
/// </summary>
unsigned Aud_Frame_Capacity(AUDHeaderType const & header)
{
	size_t bytes;
	switch (header.Compression) {
		case AUD_CODEC_SOS:
			bytes = (size_t)header.Size * (Aud_Bits(header) / 4);
			if (header.UncompSize > 0 && (size_t)header.UncompSize > bytes) {
				bytes = (size_t)header.UncompSize;
			}
			break;

		case AUD_CODEC_WESTWOOD:
			bytes = (header.UncompSize > 0) ? (size_t)header.UncompSize : (size_t)header.Size * 4;
			break;

		default:
			bytes = (size_t)header.Size;
			break;
	}
	size_t framebytes = (size_t)Aud_Channels(header) * (Aud_Bits(header) / 8);
	return((unsigned)(bytes / framebytes));
}


bool AudChunkDecoderClass::Init(AUDHeaderType const & header)
{
	Header = header;
	ChannelCount = Aud_Channels(header);
	BitSize = Aud_Bits(header);
	Rewind();
	return(true);
}


void AudChunkDecoderClass::Rewind(void)
{
	if (Header.Compression == AUD_CODEC_SOS) {
		std::memset(&Sos, 0, sizeof(Sos));
		Sos.ChannelCount = (short)ChannelCount;
		Sos.BitSize = (short)BitSize;
		Sos.CompSize = (uint32_t)Header.Size;
		Sos.UnCompSize = (uint32_t)Header.Size * (BitSize / 4);
		if (BitSize == 16 && ChannelCount == 1) {
			sosCODECInitStream(&Sos);
		} else {
			General_sosCODECInitStream(&Sos);
		}
	}
}


unsigned AudChunkDecoderClass::Max_Chunk_Frames(void) const
{
	return(AUD_MAX_CHUNK_UNCOMP_BYTES / (ChannelCount * (BitSize / 8)));
}


unsigned AudChunkDecoderClass::Decode_Chunk(void const * payload, unsigned compsize, unsigned uncompsize, int16_t * output, unsigned capacity)
{
	if (ChannelCount == 0 || payload == nullptr || uncompsize == 0) {
		return(0);
	}
	unsigned framebytes = ChannelCount * (BitSize / 8);
	if (uncompsize > AUD_MAX_CHUNK_UNCOMP_BYTES || uncompsize % framebytes != 0 || uncompsize / framebytes > capacity) {
		return(0);
	}

	switch (Header.Compression) {
		case AUD_CODEC_SOS:
			// A chunk of the same size isn't compressed.
			if (compsize == uncompsize) {
				return(Convert(payload, uncompsize, output, capacity));
			}
			if (compsize > AUD_MAX_CHUNK_COMP_BYTES) {
				return(0);
			}
			Sos.Source = (char *)payload;
			Sos.Dest = (char *)Native;
			if (BitSize == 16 && ChannelCount == 1) {
				sosCODECDecompressData(&Sos, uncompsize);
			} else {
				General_sosCODECDecompressData(&Sos, uncompsize);
			}
			return(Convert(Native, uncompsize, output, capacity));

		case AUD_CODEC_WESTWOOD:
			if (compsize == uncompsize) {
				return(Convert(payload, uncompsize, output, capacity));
			}
			if (!Aud_Decode_Westwood(payload, compsize, Native, uncompsize)) {
				return(0);
			}
			return(Convert(Native, uncompsize, output, capacity));

		default:
			return(0);
	}
}


unsigned AudChunkDecoderClass::Convert_Raw(void const * data, size_t bytes, int16_t * output, unsigned capacity)
{
	if (ChannelCount == 0 || data == nullptr) {
		return(0);
	}
	unsigned framebytes = ChannelCount * (BitSize / 8);
	size_t frames = bytes / framebytes;
	if (frames > capacity) {
		frames = capacity;
	}
	return(Convert(data, (unsigned)(frames * framebytes), output, capacity));
}


unsigned AudChunkDecoderClass::Convert(void const * native, unsigned bytes, int16_t * output, unsigned capacity) const
{
	unsigned framebytes = ChannelCount * (BitSize / 8);
	unsigned frames = bytes / framebytes;
	if (frames > capacity) {
		frames = capacity;
	}
	unsigned samples = frames * ChannelCount;
	if (BitSize == 16) {
		std::memcpy(output, native, (size_t)samples * sizeof(int16_t));
	} else {
		unsigned char const * source = (unsigned char const *)native;
		for (unsigned i = 0; i < samples; i++) {
			output[i] = (int16_t)(((int)source[i] - 128) << 8);
		}
	}
	return(frames);
}


/// <summary>
/// Stops at a damaged chunk and returns the number of frames before it.
/// </summary>
unsigned Aud_Decode(void const * data, size_t size, int16_t * output, unsigned capacity, AudioPcmFormat & format)
{
	AUDHeaderType header;
	if (!Aud_Read_Header(data, size, header) || output == nullptr || capacity == 0) {
		return(0);
	}

	AudChunkDecoderClass decoder;
	decoder.Init(header);
	format.Rate = decoder.Rate();
	format.Channels = decoder.Channels();

	unsigned char const * cursor = (unsigned char const *)data + sizeof(AUDHeaderType);
	size_t remaining = (size_t)header.Size;
	if (size != 0 && size - sizeof(AUDHeaderType) < remaining) {
		remaining = size - sizeof(AUDHeaderType);
	}

	if (!decoder.Is_Chunked()) {
		return(decoder.Convert_Raw(cursor, remaining, output, capacity));
	}

	unsigned frames = 0;
	while (remaining >= sizeof(AUDChunkHeaderType) && frames < capacity) {
		AUDChunkHeaderType chunk;
		std::memcpy(&chunk, cursor, sizeof(chunk));
		cursor += sizeof(chunk);
		remaining -= sizeof(chunk);

		if (chunk.Magic != AUD_CHUNK_MAGIC || chunk.CompSize > remaining) {
			break;
		}
		unsigned produced = decoder.Decode_Chunk(cursor, chunk.CompSize, chunk.UncompSize, output + (size_t)frames * format.Channels, capacity - frames);
		if (produced == 0) {
			break;
		}
		frames += produced;
		cursor += chunk.CompSize;
		remaining -= chunk.CompSize;
	}
	return(frames);
}


enum SCodeType {
	CODE_2BIT,		// Bit packed 2 bit delta.
	CODE_4BIT,		// Nibble packed 4 bit delta.
	CODE_RAW,		// Raw sample.
	CODE_SILENCE	// Run of silence.
};
static signed int const _2bitdecode[4] = {-2, -1, 0, 1};
static signed int const _4bitdecode[16] = {-9, -8, -6, -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5, 6, 8};


// Based on AudioUnzap from the movie library, but it checks the size of both buffers.
bool Aud_Decode_Westwood(void const * source, unsigned compsize, unsigned char * dest, unsigned uncompsize)
{
	unsigned int	previous = 0x0080;
	signed char const	*s = (signed char const *)source;
	unsigned char	*d = dest;
	unsigned int	size = uncompsize;
	unsigned int	incount = 0;

	/*
	**	Uncompress the source data until the buffer is filled.
	*/
	while (size > 0) {
		signed char code;		// Compression code.
		int counter;

		if (incount >= compsize) {
			return(false);
		}
		code = *s++;
		counter = (code & 0x3F) + 1;
		incount++;

		switch ((code >> 6) & 0x03) {
			case CODE_RAW:

				/*
				**	The "raw" code could actually contain an embedded 5 bit delta.
				**	If this is the case then this is a self contained code.  Extract
				**	and process the delta.
				*/
				if ((counter-1) & 0x20) {
					counter = (counter-1) & 0x1F;
					if (counter & 0x10) counter |= 0xFFE0;
					previous = *d++ = previous + counter;
					size--;

				} else {

					/*
					**	Normal run of raw samples.
					*/
					if (incount + counter > compsize || (unsigned)counter > size) {
						return(false);
					}
					// The movie library uses the same buffer for source and dest.
					std::memmove(d, s, counter);
					incount += counter;
					size -= counter;
					d += counter-1;
					s += counter;
					previous = *d++;
				}
				break;

			case CODE_4BIT:
				if (incount + counter > compsize || (unsigned)counter * 2 > size) {
					return(false);
				}
				while (counter) {
					int delta;

					delta = *s++;
					incount++;

					previous += (signed)_4bitdecode[delta & 0x0F];
					if (((signed)previous) < 0) previous = 0;
					if (((signed)previous) > 255) previous = 255;
					*d++ = previous;
					size--;

					previous += (signed)_4bitdecode[(delta >> 4) & 0x0F];
					if (((signed)previous) < 0) previous = 0;
					if (((signed)previous) > 255) previous = 255;
					*d++ = previous;
					size--;

					counter--;
				}
				break;

			case CODE_2BIT:
				if (incount + counter > compsize || (unsigned)counter * 4 > size) {
					return(false);
				}
				while (counter) {
					int delta;

					delta = *s++;
					incount++;

					previous += (signed)_2bitdecode[delta & 0x03];
					if (((signed)previous) < 0) previous = 0;
					if (((signed)previous) > 255) previous = 255;
					*d++ = previous;
					size--;

					previous += (signed)_2bitdecode[(delta >> 2) & 0x03];
					if (((signed)previous) < 0) previous = 0;
					if (((signed)previous) > 255) previous = 255;
					*d++ = previous;
					size--;

					previous += (signed)_2bitdecode[(delta >> 4) & 0x03];
					if (((signed)previous) < 0) previous = 0;
					if (((signed)previous) > 255) previous = 255;
					*d++ = previous;
					size--;

					previous += (signed)_2bitdecode[(delta >> 6) & 0x03];
					if (((signed)previous) < 0) previous = 0;
					if (((signed)previous) > 255) previous = 255;
					*d++ = previous;
					size--;

					counter--;
				}
				break;

			default:
			case CODE_SILENCE:
				if ((unsigned)counter > size) {
					return(false);
				}
				std::memset(d, previous, counter);
				d += counter;
				size -= counter;
				break;
		}
	}
	return(true);
}


/// <summary>
/// For WAV, OGG, FLAC and MP3 files.
/// </summary>
bool Audio_Decode_Other(void const * data, size_t size, std::vector<int16_t> & output, AudioPcmFormat & format)
{
	output.clear();
	if (data == nullptr || size == 0) {
		return(false);
	}

	ma_decoder_config config = ma_decoder_config_init(ma_format_s16, 0, 0);
	ma_decoder decoder;
	if (ma_decoder_init_memory(data, size, &config, &decoder) != MA_SUCCESS) {
		return(false);
	}

	ma_format outformat;
	ma_uint32 channels = 0;
	ma_uint32 rate = 0;
	if (ma_decoder_get_data_format(&decoder, &outformat, &channels, &rate, nullptr, 0) != MA_SUCCESS || channels == 0 || channels > 2 || rate == 0) {
		ma_decoder_uninit(&decoder);
		return(false);
	}

	unsigned const PIECE = 4096;
	std::vector<int16_t> piece((size_t)PIECE * channels);
	for (;;) {
		ma_uint64 read = 0;
		ma_result result = ma_decoder_read_pcm_frames(&decoder, piece.data(), PIECE, &read);
		if (read > 0) {
			output.insert(output.end(), piece.begin(), piece.begin() + (size_t)read * channels);
		}
		if (result != MA_SUCCESS || read < PIECE) {
			break;
		}
	}
	ma_decoder_uninit(&decoder);

	format.Rate = rate;
	format.Channels = channels;
	return(!output.empty());
}


/// <summary>
/// Returns 0 if the length can't be found. This changes the position in the source.
/// </summary>
uint64_t Audio_Ogg_Length_Frames(AudioByteSourceClass & source)
{
	size_t const TAIL = 65536;
	size_t const PAGE_HEADER = 27;
	size_t const SERIAL = 14; // Offset of the ID of the stream.

	unsigned char first[PAGE_HEADER];
	if (!source.Seek(0) || source.Read(first, sizeof(first)) != sizeof(first) || std::memcmp(first, "OggS", 4) != 0) {
		return(0);
	}

	size_t size = source.Size();
	size_t start = size > TAIL ? size - TAIL : 0;
	std::vector<unsigned char> tail(size - start);
	if (!source.Seek(start) || source.Read(tail.data(), tail.size()) != tail.size()) {
		return(0);
	}

	// Find the last page. Its position is the number of frames in the file.
	for (size_t i = tail.size() >= PAGE_HEADER ? tail.size() - PAGE_HEADER + 1 : 0; i-- > 0;) {
		if (std::memcmp(&tail[i], "OggS", 4) != 0 || tail[i + 4] != 0 || std::memcmp(&tail[i + SERIAL], &first[SERIAL], 4) != 0) {
			continue;
		}
		uint64_t granule = 0;
		for (int b = 7; b >= 0; b--) {
			granule = (granule << 8) | tail[i + 6 + b];
		}
		// -1 means that the page has no position.
		if (granule != ~(uint64_t)0) {
			return(granule);
		}
	}
	return(0);
}


struct AudioOtherStreamDecoderClass::DataClass {
	ma_decoder Decoder;
	AudioByteSourceClass * Source;
	unsigned Rate;
	unsigned Channels;

	static ma_result Read_Proc(ma_decoder * decoder, void * buffer, size_t bytes, size_t * read)
	{
		DataClass * data = (DataClass *)decoder->pUserData;
		*read = data->Source->Read(buffer, bytes);
		return(*read == 0 && bytes > 0 ? MA_AT_END : MA_SUCCESS);
	}

	static ma_result Seek_Proc(ma_decoder * decoder, ma_int64 offset, ma_seek_origin origin)
	{
		DataClass * data = (DataClass *)decoder->pUserData;
		ma_int64 target;
		switch (origin) {
			case ma_seek_origin_start:
				target = offset;
				break;
			case ma_seek_origin_current:
				target = (ma_int64)data->Source->Position() + offset;
				break;
			default:
				target = (ma_int64)data->Source->Size() + offset;
				break;
		}
		if (target < 0 || (size_t)target > data->Source->Size()) {
			return(MA_BAD_SEEK);
		}
		return(data->Source->Seek((size_t)target) ? MA_SUCCESS : MA_BAD_SEEK);
	}
};


AudioOtherStreamDecoderClass::AudioOtherStreamDecoderClass(void)
{
}


AudioOtherStreamDecoderClass::~AudioOtherStreamDecoderClass(void)
{
	Close();
}


/// <summary>
/// Don't delete the source before Close.
/// </summary>
bool AudioOtherStreamDecoderClass::Open(AudioByteSourceClass & source)
{
	Close();
	std::unique_ptr<DataClass> data(new (std::nothrow) DataClass());
	if (data == nullptr) {
		return(false);
	}
	data->Source = &source;
	data->Rate = 0;
	data->Channels = 0;

	ma_decoder_config config = ma_decoder_config_init(ma_format_s16, 0, 0);
	if (ma_decoder_init(DataClass::Read_Proc, DataClass::Seek_Proc, data.get(), &config, &data->Decoder) != MA_SUCCESS) {
		return(false);
	}

	ma_format format;
	ma_uint32 channels = 0;
	ma_uint32 rate = 0;
	if (ma_decoder_get_data_format(&data->Decoder, &format, &channels, &rate, nullptr, 0) != MA_SUCCESS || channels == 0 || channels > 2 || rate == 0) {
		ma_decoder_uninit(&data->Decoder);
		return(false);
	}
	data->Rate = rate;
	data->Channels = channels;
	Data = std::move(data);
	return(true);
}


void AudioOtherStreamDecoderClass::Close(void)
{
	if (Data != nullptr) {
		ma_decoder_uninit(&Data->Decoder);
		Data.reset();
	}
}


unsigned AudioOtherStreamDecoderClass::Rate(void) const
{
	return(Data != nullptr ? Data->Rate : 0);
}


unsigned AudioOtherStreamDecoderClass::Channels(void) const
{
	return(Data != nullptr ? Data->Channels : 0);
}


unsigned AudioOtherStreamDecoderClass::Read(int16_t * output, unsigned frames)
{
	if (Data == nullptr || frames == 0) {
		return(0);
	}
	ma_uint64 read = 0;
	ma_decoder_read_pcm_frames(&Data->Decoder, output, frames, &read);
	return((unsigned)read);
}


bool AudioOtherStreamDecoderClass::Rewind(void)
{
	return(Data != nullptr && ma_decoder_seek_to_pcm_frame(&Data->Decoder, 0) == MA_SUCCESS);
}


uint64_t AudioOtherStreamDecoderClass::Length_Frames(void) const
{
	ma_uint64 frames = 0;
	if (Data == nullptr || ma_decoder_get_length_in_pcm_frames(&Data->Decoder, &frames) != MA_SUCCESS) {
		return(0);
	}
	return((uint64_t)frames);
}
