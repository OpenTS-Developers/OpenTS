---
format_id: vqa
title: VQA video
summary: Movies for the full screen, the radar, the menus and the map selection.
kind: binary
extensions:
  - .VQA
role: video
related:
  - { type: format, id: mix }
source_files:
  - code/audio/audiomovie.cpp
  - code/movie.cpp
  - code/movies.cpp
  - code/rules.cpp
  - code/vqa.cpp
  - code/vqalib/buffer_.cpp
  - code/vqalib/drawer.cpp
  - code/vqalib/loader.cpp
  - code/vqalib/task.cpp
  - code/vqalib/vqafile.h
---

A `.VQA` file contains a movie, with or without sound. The game plays it in one of these places:

- On the full screen. During a mission, the game is paused until the movie ends.
- In the radar, while the mission goes on.
- In a graphical menu or on the [map selection](/formats/mapsel-ini/#map-selection) of a campaign.

## Registering a movie

Settings such as [`Intro`](/keys/intro/) and [`FinalMovie`](/keys/finalmovie/) only accept movies from the `[Movies]` list. To add a movie, enter its name there without the extension, and put the file into a [MIX archive](/formats/vqa/#finding-the-file).

```ini title="art.ini"
[Movies]
; the original entries stay above
200=MYMOVIE             ; plays MYMOVIE.VQA
```

:::danger
A movie name can have at most 15 characters. A longer one overwrites memory when the movie plays, and the game can crash.

:::

**Add new movies at the end of the list.** Trigger actions and team missions contain the position of the movie in the list, counted from `0`. If you insert one, existing maps show the wrong movies.

- The game reads `[Movies]` from `art.ini` and then from `artfs.ini`, so the entries of `artfs.ini` come last. A new entry in `art.ini` moves those that are only in `artfs.ini`. [`opents.ini`](/formats/opents-ini/#the-files-it-reads) can set other files.
- The keys don't matter, but have to differ within a file. If two entries have the same key, only the later one is used, at its own position.
- A name that is already in the list is skipped, regardless of upper and lower case, and doesn't count for the position. An entry `<none>` does count, each time.
- An empty entry is ignored.

If a setting contains `<none>` or a name that isn't in the list, the setting doesn't change.

These movies don't need an entry, because the game uses their file names directly:

- the movies when the game starts and the intro movies in the menu
- the movie before the first mission of a campaign, from [`CD`](/keys/cd/)
- the movie of the score screen
- the movies of the graphical menus and the map selection

## Finding the file

The game only plays movies from a [MIX archive](/formats/mix/), such as `MOVIES10.MIX` or an `EXPAND` archive. The archive has to be a loose file and must not be [cached](/formats/mix/#caching), so don't use `PCACHE.MIX` or an `ECACHE` archive. If a movie exists as a loose file and in an archive, the one in the archive plays.

The only exception is `SIZZLE1.VQA`, one of the intro movies in the menu. It can be a loose file, which then comes before the one in an archive.

## Requirements

A movie on the full screen plays if all of this is true:

1. The game is in a menu or a campaign. In skirmish and multiplayer, a client has to [turn movies on](/systems/starting-forces/#movies).
2. The file is in a suitable archive.
3. The [chunks](/formats/vqa/#chunks), the [header](/formats/vqa/#header) and the [sound](/formats/vqa/#sound) are valid.
4. The movie has at least 14 frames.
5. The picture is at least 320 pixels wide or at least 200 pixels high.

For the radar, the size doesn't matter. For the menus and the map selection, only 2, 3 and 4 matter.

| Place | Size and position |
| --- | --- |
| Full screen | Original size in the center, or scaled to the screen with [`StretchMovies`](/keys/stretchmovies/) |
| Score screen | Always original size in the center |
| Radar | Original size. Everything beyond 153×128 pixels is cut off on the right and at the bottom |
| Map selection | Original size in an area of 640×400 pixels, so use this size |

Every movie plays once. Loops in the file aren't used.

## Chunks

A file consists of chunks. Each has an ID of four characters, a length of four bytes and then its data. The length is big-endian and doesn't include the ID and the length itself. If it is odd, one byte of padding follows the data.

A movie with sound begins like this, for example:

```text
FORM            the whole file
  WVQA          four characters without a length
  VQHD          header, 42 bytes
  FINF          frame table
  SND2          sound
  VQFR          first frame
    CBFZ        codebook
    VPTZ        pointers
  SND2          sound
  VQFR          second frame
    VPTZ        pointers
  ...           further frames
```

The file has to begin with `FORM`, a length other than `0`, and `WVQA`. Otherwise it doesn't open.

### Before the frames

Put `VQHD` first and `FINF` last. The others can be in any order:

| Chunk | Contents |
| --- | --- |
| `VQHD` | The [header](/formats/vqa/#header), required. It has to be exactly 42 bytes long |
| `LINF` | Table of loops. Starts with `LINH`. If its count isn't `0`, `LIND` follows |
| `CINF` | Table of codebooks. Starts with `CINH`. `CIND` follows if its count isn't `0` and "frames per codebook" in the header is `0` |
| `PINF` | Table of palettes. Starts with `PINH`. If its count isn't `0`, `PIND` follows |
| `MFCI` | Table of additional chunk types. Starts with `MFCH`, followed by `MFCD` for static entries and `MFCT` for the others, if there are any. The game loads the listed chunks, but doesn't use them |
| `MSCI` | Table of additional chunk types. Starts with `MSCH`. If its count isn't `0`, `MSCT` follows. The game loads the listed chunks, but doesn't use them |
| `CLIP` | Clipping rectangle, has no effect |
| `FINF` | Frame table, required. The frames follow after it |
| Any other | Is skipped |

- If a chunk of a table is missing or in the wrong place, such as `CINH` in `CINF`, the movie doesn't open.
- The game doesn't use any of these chunks after `FINF`.
- A movie with `0` for "frames per codebook" needs a `CINF`.
- `FINF` has four bytes for each frame, little-endian. The lower 28 bits are the offset of the frame in the file, divided by 2. The upper four bits are flags: bit 31 for a key frame, bit 30 for a palette, bit 29 for synchronization. Bit 28 has no name.

### Frames

A `VQFR` or `VQFK` chunk contains the chunks of one frame. `VQFK` is a key frame.

| Chunk | Contents |
| --- | --- |
| `CBF0`, `CBFZ` | Complete codebook, uncompressed or compressed |
| `CBP0`, `CBPZ` | Part of a codebook, uncompressed or compressed |
| `CPL0`, `CPLZ` | Palette, uncompressed or compressed |
| `VPT0`, `VPTD` | Pointers, uncompressed |
| `VPTZ`, `VPDZ` | Pointers, compressed |
| `VPTK`, `VPKZ` | Pointers of a key frame, uncompressed or compressed |
| `VPTR`, `VPRZ` | Run-length pointers, without or with additional compression |

The compressed codebooks, palettes and pointers use LCW. The pointers specify where each codebook block belongs in the picture. Any other chunk inside a `VQFR` or `VQFK` ends the movie at this frame.

The same chunks can also be outside of `VQFR` and `VQFK`. The frame then ends with its pointers. A `VQFL` chunk contains such chunks for a loop and doesn't end a frame.

### Sound chunks

Sound chunks are between the frames:

| Chunk | Contents |
| --- | --- |
| `SND0` | Uncompressed sound |
| `SND1` | Westwood compression, as in [AUD](/formats/aud/) files |
| `SND2` | ADPCM compression, only for 16 bits |
| `SN2J` | State of the ADPCM decoder, 12 bytes |
| `SNA0`, `SNA1`, `SNA2` | Second sound track, is skipped |

The data of `SND1` begins with the uncompressed and compressed sizes, two bytes each, little-endian. If they are equal, the sound is uncompressed. If a chunk can't be decoded to its uncompressed size, this part of the movie has no proper sound.

Chunks whose type is listed in `MFCI` or `MSCI` can also be here. Any other chunk between the frames is skipped.

## Header

`VQHD` contains these 42 bytes. Unlike the lengths of the chunks, all values are little-endian.

| Offset | Size | Value | Meaning |
| --- | --- | --- | --- |
| 0 | 2 | Version | Changes how some values and chunks are read, see [below](/formats/vqa/#versions) |
| 2 | 2 | Flags | Bit 0: has sound. Without it, the movie is silent. Bit 1: has a second sound track. Bit 2: transparent blocks. Bit 3: the player can jump to another place in the sound. Bit 4: loop frames. The game doesn't need bits 1, 3 and 4 |
| 4 | 2 | Frames | Number of frames that are played |
| 6 | 2 | Width | Width of the picture in pixels, a multiple of the block width |
| 8 | 2 | Height | Height of the picture in pixels, a multiple of the block height |
| 10 | 1 | Block width | Pixels, not `0` |
| 11 | 1 | Block height | Pixels, not `0` |
| 12 | 1 | Frame rate | Frames per second, above `0` |
| 13 | 1 | Frames per codebook | How many frames use the same codebook. `0`: the `CINF` chunk sets it |
| 14 | 2 | One-color blocks | Not used |
| 16 | 2 | Codebook entries | Number of blocks in a codebook |
| 18 | 2 | X position | Not used |
| 20 | 2 | Y position | Not used |
| 22 | 2 | Largest frame | Size of the largest pointer chunk, in bytes, or from version 3 on in units of 256 bytes. `0`: calculated from the size of the picture |
| 24 | 2 | Sample rate | Samples of the sound per second |
| 26 | 1 | Channels | `1` or `2` |
| 27 | 1 | Bits per sample | `8` or `16` |
| 28 | 2 | Second sample rate | Not used, for the second sound track |
| 30 | 1 | Second channels | Not used, for the second sound track |
| 31 | 1 | Second bits per sample | Not used, for the second sound track |
| 32 | 1 | Color mode | `1` or `4`, see [below](/formats/vqa/#picture) |
| 33 | 1 | Padding | Not used |
| 34 | 4 | Largest codebook | Size of the largest codebook in the file, in bytes. `0`: the limit below |
| 38 | 4 | Sound preload | Not used, because the game never jumps to another place in a movie |

The movie doesn't open if "largest codebook" is higher than this limit:

```text
size  = codebook entries × block width × block height + 1,
        rounded up to a multiple of 4
limit = size × 2 for color modes 1 and 4, otherwise size
```

If "largest frame" is `0`, the game uses two bytes for each block of the picture and one more byte, rounded up to a multiple of 4.

### Picture

Use one of these combinations:

| Color mode | Block size |
| --- | --- |
| `1` | 4×4 |
| `4` | 4×4 or 4×2 |

These are movies with 16-bit colors. Color mode `0`, with a palette of 256 colors, doesn't produce a correct picture. With other block sizes, the picture is wrong or missing.

### Versions

- Below version 3, the compressed codebook, palette and pointer chunks have no terminating byte. The game adds it.
- Below version 3, "largest frame" is in bytes, from version 3 on in units of 256 bytes.
- Below version 2, the size of the sound buffer is calculated for 22050 Hz, 8 bits and one channel. The sound still plays with the values in the header.

## Sound

The sound needs one or two channels, 8 or 16 bits, and a sample rate of at least 5,462. With other values, the movie doesn't play. If the computer has no sound device, these values don't matter, and the movie plays without sound.

Only one movie with sound can be open at a time. While a movie with sound plays in the radar or waits for its turn there, another movie with sound doesn't play.

The picture follows the sound. If there is no sound, or it ends before the picture, the movie continues with the frame rate from the header. The time during which the movie is paused doesn't count.
