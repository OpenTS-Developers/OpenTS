---
format_id: sound-ini
title: SOUND.INI
summary: How to add and change sound effects in sound.ini and sound01.ini.
kind: file
filenames:
  - SOUND.INI
  - SOUND01.INI
key_scopes:
  - file: sound01.ini
    section:
      kind: identifier
      source: sound
related:
  - { type: format, id: aud }
  - { type: format, id: opents-ini }
source_files:
  - code/init.cpp
  - code/vocini.cpp
  - code/voc.cpp
---

`sound.ini` contains the sound effects of the game. This example adds two sounds. Both can then be set in the rules, such as in the [`Report`](/keys/report/#scope-weapontype) of a weapon:

```ini title="sound01.ini"
[SoundList]
; after the original entries
1000=RAILSHOT           ; a number that isn't in sound.ini either
1001=BASEALARM

[RAILSHOT]
Sounds=SHOT1 SHOT2      ; SHOT1.WAV and SHOT2.WAV, for example
Control=RANDOM
```

`BASEALARM` has no section, so it plays the file with its name, such as `BASEALARM.WAV`, with the settings from [`[Defaults]`](#defaults).

Sounds can have [several samples](/systems/sound-effects/#several-samples), a [range](/systems/sound-effects/#distance) and [loops](/systems/sound-effects/#loops). The [audio files](/systems/sound-effects/#audio-files) can have several formats.

## The two files

The game reads `sound.ini` and then `sound01.ini`, even without Firestorm, and treats them as [one file](/formats/ini-syntax/#repeats-and-later-files). If both have the same setting in the same section, the one in `sound01.ini` is used.

One of the files is enough. If both are missing, the game doesn't start. [`opents.ini`](/formats/opents-ini/#the-files-it-reads) can give them other names.

They are only read when the game starts, so a map can't change or add sounds. You can still specify other existing sounds in the map's rules.

## `[SoundList]`

Every sound needs an entry in this list, with a name of at most 31 characters. A sound's section is ignored if its name isn't in `[SoundList]`. The `[Defaults]` and `[General]` sections don't need entries in the list.

**Add new sounds at the end of the list in `sound01.ini`,** or in `sound.ini` if your mod only has this file. Triggers, team missions and saved games store the position of a sound in the list, counted from `0`. If you add or remove a sound before others, existing maps play the wrong ones for those after it.

With both files, the entries of `sound.ini` come first, so a new one there moves all sounds of `sound01.ini`.

The number in front of the `=` isn't the position. But if it is the same in both files, the entry in `sound01.ini` replaces the one in `sound.ini`, and the sounds after it move up.

These names have a special use:

| Sound | When it is played |
| --- | --- |
| `IONSTORM` | During an [ion storm](/systems/ion-storms/#sound-and-music), in place of its music track |
| `Notify` | While a mission is loading |

## `[Defaults]`

The settings in this section apply to all sounds that don't set them in their own section:

```ini title="sound.ini"
[Defaults]
Priority=50
Range=20
```

All settings of a sound work here except [`Sounds`](/keys/sounds/).

If a sound has its own [`Control`](/keys/control/) or [`Type`](/keys/type/#scope-sounds), the words from `[Defaults]` aren't added to it, so repeat those that you need. If it has its own `Control`, repeat [`Attack`](/keys/attack/) and [`Decay`](/keys/decay/) too.

## `[General]`

This section only has one setting, [`Channels`](/keys/channels/): how many sounds can play at the same time.

## Debug log

The [debug log](/using/debug-logging/) lists wrong words in some settings, always with the name `SOUND.INI`, even if they are in `sound01.ini`:

| Message | What to check |
| --- | --- |
| `SOUND.INI: unknown Control flag '...'` | The words in [`Control`](/keys/control/) |
| `SOUND.INI: unknown Type flag '...'` | The words in [`Type`](/keys/type/#scope-sounds) |
| `SOUND.INI: unknown priority '...'` | The word in [`Priority`](/keys/priority/#scope-sounds) |
| `Failed to read SOUND.INI or SOUND01.INI!` | Whether the game can find at least one of the two files |
| `Audio: no output device, sound disabled` | The sound settings of Windows |

It doesn't mention audio files that are missing.
