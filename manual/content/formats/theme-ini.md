---
format_id: theme-ini
title: THEME.INI
summary: The list of music tracks, the settings of each track, and how the music fades.
kind: file
filenames:
  - THEME.INI
  - THEME01.INI
key_scopes:
  - file: theme01.ini
    section:
      kind: identifier
      source: theme
  - file: theme01.ini
    section:
      kind: literal
      name: General
related:
  - { type: format, id: aud }
  - { type: format, id: opents-ini }
source_files:
  - code/init.cpp
  - code/theme.cpp
  - code/themeini.cpp
---

This adds a music track for GDI players. Its music is in a file such as `CONVOY.OGG` in the game folder:

```ini title="theme01.ini"
[Themes]
33=CONVOY               ; example track

[CONVOY]
Name=Desert Convoy      ; title in the sound options
Side=GDI
```

| Section | Contents |
| --- | --- |
| `[Themes]` | The [list of all tracks](/formats/theme-ini/#track-list) |
| One for each track, with its ID as the name | The [title and file](/systems/music/#new-tracks) of the track, and [when it is in the playlist](/systems/music/#playlist) |
| `[General]` | How tracks [fade](/systems/music/#track-changes), and the [volume during an ion storm](/systems/ion-storms/#sound-and-music) |

The main menu, the map selection, the score screen and the credits use [tracks with certain IDs](/systems/music/#menus-and-screens), such as `INTRO`.

## Track list

Each line of `[Themes]` adds one track, such as `33=CONVOY`:

- The number in front of the `=` is only a label, but it must not appear twice, even in different files. If `theme01.ini` uses a label from `theme.ini`, the new track replaces the old one and takes its position from `theme01.ini`.
- The ID after the `=` can have up to 31 characters. It is also the name of the track's section, and of its audio file unless you set [`Sound`](/keys/sound/). [`Theme`](/keys/theme/) in a map needs this ID.
- The [trigger action](/mapping/actions/taction-play-music/) and the [team mission](/mapping/missions/tmission-play-music/) that play music need the position of the track in the list. It is counted from `0`, regardless of the labels, and the tracks of `theme01.ini` come after the ones from `theme.ini`. The numbers in the sound options are different, because they start at `1` and only count the tracks of the playlist.

Add new tracks at the end of the list: in `theme01.ini` if your mod has this file, or else in `theme.ini`. If you insert or remove a track further up, the positions of all tracks after it change, and triggers and teams in existing maps can play other tracks.

:::caution
A new ID must not be part of the `Name` of a track further up in the list, or the new track is missing. For example, `DUSK` doesn't work after a track with `Name=Dusk Hour`.
:::

## Files

The game reads `theme.ini` first and then `theme01.ini`, even without Firestorm. If both have the same setting in the same section, the value from `theme01.ini` is used. One of the two files is enough. If both are missing, the game doesn't start. You can change their names in [`opents.ini`](/formats/opents-ini/#the-files-it-reads).

They are only read when the game starts. Rules files and maps can't add or change tracks.
