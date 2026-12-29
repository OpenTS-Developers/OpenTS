---
format_id: mix
title: MIX archives
summary: Which MIX archives the game loads, which copy of a file it uses, and how an archive is built.
kind: binary
extensions:
  - .MIX
role: archive
source_files:
  - code/mixfile.h
  - code/mixfile.cpp
  - code/ccfile.cpp
  - code/init.cpp
---

Put new and changed files into one of these places:

| File | Place |
| --- | --- |
| INI files, missions, voxels and sounds | One of the game's folders, or any archive |
| Multiplayer maps (`.MPR`) | One of the game's folders |
| Most `.SHP` files, palettes, fonts and the mouse cursor | `PCACHE.MIX` or an `ECACHE` archive |
| Movies | An archive such as `MOVIES10.MIX`, or an `EXPAND` archive |

For `EXPAND`, `ECACHE` and `MOVIES` archives, choose a name that isn't used yet. `EXPAND` and `ECACHE` need two digits: the game doesn't load `EXPAND1.MIX`.

If the game doesn't use your file, there is usually another copy that is [found first](#search-order), or the file is one of those that only work in [cached archives](#caching).

## Search order

The game looks for a file in [its folders](/formats/opents-ini/#the-order-files-are-searched-for-in) first and then in the archives, in the order of this table. The first copy is used. File names aren't case-sensitive.

| # | Archive | Required | Cached |
| --- | --- | --- | --- |
| 1 | `PATCH.MIX` | No | No |
| 2 | `PCACHE.MIX` | No | Yes |
| 3 | `EXPAND99.MIX` to `EXPAND00.MIX` | No | No |
| 4 | `ECACHE99.MIX` to `ECACHE00.MIX` | No | Yes |
| 5 | [Archives of the side](#side-archives), during a game | | |
| 6 | `TIBSUN.MIX` | No | No |
| 7 | `CACHE.MIX` | Yes | Yes |
| 8 | `LOCAL.MIX` | No | No |
| 9 | `CONQUER.MIX` | Yes | Yes |
| 10 | All `MAPS*.MIX`, in alphabetical order | No | No |
| 11 | `MULTI.MIX` | No | No |
| 12 | `SOUNDS01.MIX` | If Firestorm is installed | Yes |
| 13 | `SOUNDS.MIX` | Yes | Yes |
| 14 | `SCORES.MIX`, then `SCORES01.MIX` | No | No |
| 15 | All `MOVIES*.MIX`, in alphabetical order | No | No |
| 16 | Archives of the [theater](#theater-archives), [EVA](#eva-archives) and the menu (`GMENU.MIX`) | | |

If a required archive is missing or can't be [cached](#caching), the game doesn't start. The sound archives aren't cached if there is no sound device or the game was started with [`-XQ`](/using/command-line/#quiet), but they still have to exist.

`PATCH.MIX` and all `EXPAND`, `MAPS` and `MOVIES` archives have to be in a folder. The others can also be inside another archive, as `CACHE.MIX` is in the original `TIBSUN.MIX`.

:::danger

Don't put an archive into a cached one, such as `PCACHE.MIX` or an `ECACHE` archive. The game can crash when it loads the inner archive or reads a file from it.

:::

Some files don't follow this order:

- The files under [Caching](#caching) are only read from cached archives.
- Movies, except `SIZZLE1.VQA`, are only read from archives, so the game ignores a loose copy. The archive has to be in a folder itself and can't be a cached one.
- For sounds and music, the [type of the file](/systems/sound-effects/#audio-files) comes first: a `.WAV` in an archive is used before a loose `.AUD`.
- Some files of the score screen and the map selection, such as `TEXT1.AUD` and `FULLFNT3.SHP`, are used from a cached archive before a loose copy.
- `opents.ini` has to be a loose file.

`firestrm.ini` has to be in a folder or in archives 1 to 4, or the game doesn't [offer Firestorm](/using/game-data/).

The game never writes into an archive.

## Caching

The game loads cached archives into memory completely. From all others, it reads a file from the disk when it needs it. Some files are only read from cached archives, among them:

- `.SHP` files of infantry, vehicles, buildings, animations, overlays, smudges, trees and rocks
- cameos, pips, shroud and fog, and the graphics of the sidebar
- theater palettes and unit palettes, `SIDEBAR.PAL` and `CAMEO.PAL`
- the mouse cursor, and the fonts of the game's own interface

To replace one of them, put it into `PCACHE.MIX` or an `ECACHE` archive. For animations, overlays and the main SHP of a building, [`DemandLoad=yes`](/keys/demandload/) allows a loose `.SHP` or one in any archive. For the buildup of a building, this is [`DemandLoadBuildup=yes`](/keys/demandloadbuildup/).

**An uncached archive can hide such a file.** If it comes first in the search order and also has the file, the game doesn't look any further and treats the file as missing. For example, a copy in an `EXPAND` archive hides the one in an `ECACHE` archive.

## Theater archives

Each theater has three archives, named after its settings [`Root`](/keys/root/), [`Suffix`](/keys/suffix/#scope-theater) and [`IsoRoot`](/keys/isoroot/). They are searched in this order:

| Archive | For `TEMPERATE` | Cached |
| --- | --- | --- |
| `<Root>.MIX` | `TEMPERAT.MIX` | Yes |
| `<Suffix>.MIX` | `TEM.MIX` | Yes |
| `<IsoRoot>.MIX` | `ISOTEMP.MIX` | No |

They are searched after all archives from startup, and stay loaded until a map with another theater starts. If one is missing, the game continues without its files.

## Side archives

For each game, the archives of the player's side are loaded. `<nn>` is the position of the side in [`[Sides]`](/formats/rules-registries/#sides) with two digits, counted from `01`. They are searched in this order:

| # | Archive | Loaded | Required | Cached |
| --- | --- | --- | --- | --- |
| 1 | `E99SC<nn>.MIX` to `E00SC<nn>.MIX` | With Firestorm enabled | No | Yes |
| 2 | `SIDEC<nn>.MIX` | Always | Yes | Yes |
| 3 | `E99SNC<nn>.MIX` to `E00SNC<nn>.MIX` | With Firestorm enabled | No | No |
| 4 | `SIDENC<nn>.MIX` | Always | No | No |
| 5 | `E<xx>SCD<nn>.MIX` | In missions with Firestorm enabled | No | No |
| 6 | `SIDECD<nn>.MIX` | In missions, if number 5 isn't loaded | No | No |

`<xx>` is the [`RequiredAddOn`](/keys/requiredaddon-scenarios/) of the mission with two digits, so `01` for Firestorm.

If `SIDEC<nn>.MIX` is missing, the game uses the archives of the first side. If `SIDEC01.MIX` is missing too, the map or the saved game can't be loaded.

After the game, these archives stay loaded until the next one, but are searched after all others that are loaded at that moment.

:::danger

Don't put files that change the game, such as `art.ini`, into side archives. In multiplayer, every player only loads the archives of their own side, so the game can go out of sync.

:::

## EVA archives

EVA messages are in `E01VOX<nn>.MIX`, which is only loaded with Firestorm enabled, and `SPEECH<nn>.MIX`. They are searched in this order, after all archives from startup, and aren't cached.

`<nn>` is the same number as for the [side archives](#side-archives). In missions, it is the number of the side in [`SpeechSide`](/keys/speechside/). If `SPEECH<nn>.MIX` is missing, the game uses the archives of the first side. If `SPEECH01.MIX` is missing too, the map or the saved game can't be loaded.

## File layout

The rest of this page is for programs that read or write archives. All numbers are little-endian unless the text says otherwise.

| Part | Size in bytes | Contents |
| --- | --- | --- |
| Flags | 4 | Optional |
| Key | 80 | Only in encrypted archives |
| Header | 6 | Number of files and size of the data |
| Index | 12 for each file | Checksum of the name, offset and size |
| Data | As in the header | The contents of the files |
| Digest | 20 | Optional, SHA-1 of the data |

The index doesn't contain the names of the files, only their checksums. To show names, a program needs a list of known ones.

This archive has flags, a digest and one file, `HELLO.TXT` with the text `Hello`:

```text
00 00                flags: always 0
01 00                flags: with digest
01 00                header: 1 file
05 00 00 00          header: 5 bytes of data
E5 06 BA 51          index: checksum of HELLO.TXT
00 00 00 00          index: offset 0
05 00 00 00          index: size 5
48 65 6C 6C 6F       data: Hello
F7 FF 9E 8B 7B B2 E0 9B 70 93
5A 5D 78 5E 0C C5 D9 D0 AB F0    digest
```

### Flags

The flags are a 16-bit `0`, followed by a 16-bit field:

| Bit | Value | Meaning |
| --- | --- | --- |
| 0 | `1` | A digest follows the data |
| 1 | `2` | Header and index are encrypted |

The game ignores the other bits. If the first 16 bits of the file aren't `0`, the archive has no flags and starts with the header. An empty archive must have flags, because its file count of `0` would otherwise be read as the start of the flags.

### Header and index

| Header field | Type | Contents |
| --- | --- | --- |
| Number of files | 16-bit signed integer | 0 to 32,767 |
| Data size | 32-bit signed integer | Size of the data in bytes, without the digest |

| Index field | Type | Contents |
| --- | --- | --- |
| Checksum | 32-bit signed integer | [Checksum](#name-checksum) of the file name |
| Offset | 32-bit signed integer | Start of the file, counted from the start of the data |
| Size | 32-bit signed integer | Size of the file in bytes |

- Sort the index by checksum, treating the checksums as signed numbers, lowest first. The game uses a binary search and may not find a file that is out of order.
- Every checksum must be unique. If two names have the same one, only one of the files can be found.
- Every file must lie completely within the data. The files can be in any order there, with gaps between them.

The data follows directly after the index, or after the last encrypted block. An archive never compresses or encrypts it. With `N` files, it starts at this offset:

| Archive | Start of the data |
| --- | --- |
| Without flags | `6 + 12 × N` |
| With flags, not encrypted | `10 + 12 × N` |
| Encrypted | `84` + (`6 + 12 × N`, rounded up to a multiple of 8) |

The size of the archive is this offset plus the data size, plus 20 if it has a digest. The game ignores anything after that. The whole file must be smaller than 2 GiB.

### Name checksum

1. Take the bytes of the file name, with its extension and without a folder, and change `a` to `z` to upper case. The name can have at most 259 bytes.
2. If the number of bytes isn't a multiple of 4, append one byte with the remainder of the division by 4. Then append the first byte of the incomplete group of four until the length is a multiple of 4.
3. Calculate the CRC-32 that ZIP uses: reflected polynomial `0xEDB88320`, start value and final XOR `0xFFFFFFFF`.

`RULES.INI` has 9 bytes, so the incomplete group is `I`, and the bytes `01 49 49` are appended. For testing:

| Name | Checksum | As a signed number |
| --- | --- | --- |
| `RULES.INI` | `0xF025A96C` | `-265967252` |
| `HELLO.TXT` | `0x51BA06E5` | `1371145957` |

### Digest

The digest is the SHA-1 of the data alone. From 512 MiB of data on, the game calculates a different value, so don't add one to such an archive. The game only checks it when it caches the archive. If it is wrong, the archive [isn't cached](#broken-archives).

### Encryption

Programs that write archives should not encrypt them, because the game doesn't need it. To read encrypted ones:

1. Read the 80 bytes after the flags as two numbers of 40 bytes, little-endian.
2. Raise each to the power 65537 modulo the public key.
3. Take the lowest 39 bytes of each result, little-endian, and append the second 39 to the first. The first 56 bytes are the Blowfish key.
4. Decrypt the header and the index together with Blowfish in ECB mode. They are padded to a multiple of 8 bytes, and the game doesn't check the padding.

The number of files `N` is in the first two bytes of the result, so decrypt the first 8 bytes to find out the length: `6 + 12 × N`, rounded up to a multiple of 8.

Encrypting needs the matching private key, which is in the source code of OpenTS.

The public key is the same for all archives. In Base64 it is `AihRvNoIbTn85FZRYNZRcT+i6KpU+maCsEqr3Q5q+LDB5tH7Tz2qQ38V`. Decoded, these are the two bytes `02 28`, followed by the 40 bytes of the number, big-endian.

## Broken archives

The game doesn't check whether an archive is valid, so a program that writes archives has to:

| Problem | Result |
| --- | --- |
| Empty file, or the file ends within the header or index | The game can crash or find files that aren't in the archive |
| Negative number of files | The game crashes or reads wrong data |
| Negative data size | The game can crash if the archive should be cached |
| Data is missing at the end | An archive that should be cached isn't. In an uncached one, only the files in the missing part are affected |
| Wrong or incomplete digest | An archive that should be cached isn't. For all others, it has no effect |
| Offset or size outside of the data | In a cached archive, the game reads other memory and can crash. In an uncached one, it reads wrong data or less than the file should have |

The game [doesn't start](#search-order) if it can't cache `CACHE.MIX` or `CONQUER.MIX`. The same normally applies to sound archives. Any other archive stays loaded, but works like an uncached one. The files that are [only read from cached archives](#caching) are then treated as missing, even if a later archive has them too.
