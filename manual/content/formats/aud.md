---
format_id: aud
title: AUD audio
summary: How an AUD file stores a sound effect, an EVA message or a music track.
kind: binary
extensions:
  - .AUD
role: audio
related:
  - { type: format, id: mix }
source_files:
  - code/audio/audiodecode.h
  - code/audio/audiodecode.cpp
  - code/audio/audiosample.cpp
  - code/audio/audiostream.cpp
  - code/voc.cpp
  - code/theme.cpp
  - code/vox.cpp
---

An AUD file contains one sound, mono or stereo, with 8 or 16 bits per sample. The original sound effects, EVA messages and music are AUD files.

A file starts with a [header](#header) of 12 bytes, followed by the data. Compressed data is divided into [blocks](#blocks). All numbers are little-endian.

## Playback

The game plays AUD files as:

- **Sound effects:** the files in [`Sounds`](/keys/sounds/). The game tries `.WAV`, `.OGG`, `.FLAC` and `.MP3` [before `.AUD`](/systems/sound-effects/#audio-files) and uses the first file that it can decode.
- **Music:** the files in [`Sound`](/keys/sound/) in [`theme.ini`](/formats/theme-ini/), with the same order of types. For an AUD file, a valid header is enough to be chosen. If its data is damaged, no other type is tried.
- **EVA messages:** always the `.AUD` file with the name of the message.
- **Fixed interface sounds,** such as `EMBLEM.AUD`, directly from a [cached archive](/formats/mix/#caching).

If a file with the extension `.AUD` has no valid AUD header but contains WAV, OGG Vorbis, FLAC or MP3 data, it plays as a sound effect, music or EVA message. This doesn't work for the fixed interface sounds.

## Header

| Offset | Type | Content |
| --- | --- | --- |
| 0 | Unsigned 16-bit | Sample rate in hertz |
| 2 | Signed 32-bit | Data size: number of bytes after the header |
| 6 | Signed 32-bit | Uncompressed size: number of bytes after decompression, in the bit depth of the file |
| 10 | Unsigned 8-bit | Flags: `1` for stereo, `2` for 16 bits. Without them, the sound is mono and has 8 bits |
| 11 | Unsigned 8-bit | Compression code: `0`, `1` or `99` |

The header is invalid if any of these is true:

- The sample rate is `0`.
- The data size is `0` or negative, or larger than the rest of the file. For the files that the [interface](/systems/sound-effects/#interface-sounds) plays directly, a size that is too large isn't noticed.
- A flag other than `1` or `2` is set.
- The compression code isn't `0`, `1` or `99`.
- The compression code is `1` and the flag for 16 bits is set.

The game plays all sample rates between 20001 and 23999 Hz at 22050 Hz, and all others as they are in the header.

The uncompressed size has to be correct with compression code `1`: a sound effect ends before the first block that would exceed it. If it is `0` or negative, the game uses four times the data size. If the uncompressed size is above `0`, the game also calculates the length of a music track from it, with every compression code.

### Example

The start of a mono file with 16 bits, 22050 Hz and compression code `99`. It has a single block with 1024 samples:

| Bytes | Content |
| --- | --- |
| `22 56` | Sample rate 22050 |
| `08 02 00 00` | Data size 520: the 8 bytes of the block header and 512 bytes of compressed data |
| `00 08 00 00` | Uncompressed size 2048 |
| `02` | Flag for 16 bits |
| `63` | Compression code `99` |
| `00 02` | First block: compressed size 512 |
| `00 08` | First block: uncompressed size 2048 |
| `AF DE 00 00` | First block: marker |

512 bytes of compressed data follow.

## Compression

| Code | Data |
| --- | --- |
| `0` | [Uncompressed](#uncompressed-data), without blocks |
| `1` | Blocks with [Westwood compression](#westwood-compression), only for 8 bits |
| `99` | Blocks with [IMA ADPCM](#ima-adpcm), for 8 and 16 bits |

### Uncompressed data

Samples with 8 bits are unsigned, with `128` as silence. Samples with 16 bits are signed. In stereo, left and right samples alternate, starting with the left one. The game ignores an incomplete sample at the end. In stereo, it also ignores a final sample that has no matching sample in the other channel.

For music and EVA messages in 16-bit stereo, use code `99`. Uncompressed files of this kind are only played correctly as sound effects, unless they are extremely short.

### Blocks

With codes `1` and `99`, the data consists of blocks without gaps between them. Each one has a header of 8 bytes:

| Offset | Type | Content |
| --- | --- | --- |
| 0 | Unsigned 16-bit | Compressed size: number of bytes after the block header |
| 2 | Unsigned 16-bit | Uncompressed size of this block in bytes |
| 4 | Unsigned 32-bit | Marker, always `0x0000DEAF` |

If both sizes are equal, the data of the block is uncompressed.

Limits of a block:

- The compressed size must be at most 2098 bytes. Sound effects can also have larger blocks if they use code `1` or the block is uncompressed, but music and EVA messages can't.
- The uncompressed size must be from 1 to 8392 bytes, and a multiple of the bytes per sample, for both channels together: 4 for 16-bit stereo, 2 for 16-bit mono and 8-bit stereo, 1 for 8-bit mono.

The sound ends before the first block that exceeds these limits, has a wrong marker, is incomplete or can't be decompressed. The blocks before it are played.

### Westwood compression

Each block is decompressed separately. The previous sample starts at `128`. The data is a series of commands. The two highest bits of a command are its type, and the other six are a number *n* from 0 to 63:

| Command | Type | What follows and what it means |
| --- | --- | --- |
| `0x00` to `0x3F` | 0 | *n* + 1 bytes with four differences of 2 bits each, lowest bits first |
| `0x40` to `0x7F` | 1 | *n* + 1 bytes with two differences of 4 bits each, lowest bits first |
| `0x80` to `0x9F` | 2 | *n* + 1 uncompressed samples |
| `0xA0` to `0xBF` | 2 | No bytes. The lowest five bits are a signed difference from -16 to 15 for one sample |
| `0xC0` to `0xFF` | 3 | No bytes. The previous sample is repeated *n* + 1 times |

The differences of the types 0 and 1 are positions in these lists, counted from `0`:

```text
2 bits: -2 -1 0 1
4 bits: -9 -8 -6 -5 -4 -3 -2 -1 0 1 2 3 4 5 6 8
```

Each difference is added to the previous sample. For the types 0 and 1, the result is limited to 0 to 255. For type 2, only its lowest 8 bits are used. In stereo, the previous sample is from the other channel because left and right samples alternate.

The commands must produce exactly the uncompressed size of the block. The game ignores bytes after that.

### IMA ADPCM

This is the usual IMA ADPCM with 4 bits per sample and the standard tables. The parts of a difference (`step`, `step / 2`, `step / 4` and always `step / 8`) are each rounded down before they are added.

- At the start of the file, the predicted sample and the step index of each channel are `0`. They continue from block to block, and aren't stored in the blocks. An uncompressed block doesn't change them.
- The lower 4 bits of a byte are the earlier sample. Each block starts with a new byte.
- In stereo, the bytes alternate: one with two samples of the left channel, one with two samples of the right channel.
- With 8 bits, the decoder works with 16 bits too. The result is the upper byte of each sample, plus `128`.

The compressed size of a block is a quarter of its uncompressed size with 16 bits, and half of it with 8 bits, rounded up to whole bytes for each channel.

## Size limit

A sound effect must not need more than 8 MiB (8,388,608 bytes) as 16-bit samples. The game calculates this from the header before it decodes the file, and doesn't play a larger one. Music and EVA messages have no such limit.

| Code | Calculated size with 16 bits | With 8 bits |
| --- | --- | --- |
| `0` | Data size | 2 × data size |
| `1` | Not possible | 2 × uncompressed size, or 8 × data size if the uncompressed size is `0` or negative |
| `99` | 4 × data size, or the uncompressed size if that is larger | 4 × data size, or 2 × uncompressed size if that is larger |

For code `99`, the data size includes the block headers. So the calculated size is larger than the decoded sound.
