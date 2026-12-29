---
title: Music
summary: "How to add music tracks, limit them to a side or to certain missions, and change the music of the menus."
category: audio-speech
keys:
  - CrossFade
  - FadeOut
  - IsScoreRepeat
  - IsScoreShuffle
  - Length
  - Name
  - Normal
  - Repeat
  - RequiredAddon
  - Scenario
  - Side
  - Sound
  - Volume
---

During a mission or match, the game plays the tracks of its playlist one after the other. Maps and triggers can start other tracks, and the menus have music too. All tracks are set up in [`theme.ini`](/formats/theme-ini/), and in `theme01.ini` if the mod has it.

## New tracks

To add a track, put an audio file into the game folder or into an [`EXPAND` archive](/formats/mix/). It can be a `.WAV`, `.OGG`, `.FLAC`, `.MP3` or `.AUD` file. Then add an ID to the list and a section with this ID:

```ini title="theme.ini"
[Themes]
33=SOMETRACK            ; any number that isn't in theme.ini or theme01.ini yet

[SOMETRACK]             ; music track
Name=                   ; string, title in the sound options
Sound=                  ; filename, without extension, default is SOMETRACK
Volume=1.0              ; float, 0 to 1 or percent without the % sign
Length=0                ; float, minutes, normally not needed
```

Add the ID at the end of the list: in `theme01.ini` if your mod has this file, or else in `theme.ini`. In other places, it can make triggers in existing maps [play other tracks](/formats/theme-ini/#track-list).

Restart the game, start a mission or match, and pick the track from the list in the sound options. If it isn't there, the game can't find or play the file, one of the [playlist settings](/systems/music/#playlist) excludes the track, or its ID [can't be used](/formats/theme-ini/#track-list).

To replace the music of an existing track, you only need a new file with the same name. For example, `SCORE.OGG` in the game folder is played instead of the original `SCORE.AUD`.

## Playlist

When a track ends during a mission or match, the next one from the playlist follows. By default, every track is in the playlist. These settings change that:

```ini title="theme.ini"
[SOMETRACK]             ; music track
Normal=yes              ; boolean, no: never in the playlist
Side=                   ; list of sides, default is all
Scenario=0              ; integer, first campaign mission with this track
RequiredAddon=0         ; integer, 0 or 1, 1: only while Firestorm is running
Repeat=no               ; boolean, yes: starts again each time it ends
```

With [shuffle](/systems/music/#sound-options), which is on by default, the next track is random, but not the same one twice in a row unless it is the only one. Without it, the tracks play in the order of the list in `theme.ini`.

The sound options and the hotkeys for the [next](/commands/nexttheme/) and [previous](/commands/prevtheme/) track have the same tracks as the playlist. Maps, triggers, teams and menus can play any track, regardless of these settings. For a track that is only meant for them, set `Normal=no`.

A track with `Repeat=yes` plays until something else changes the music. If it is in the playlist too, no other track follows it.

If a side has no track in its playlist, its players normally hear no music.

## Track changes

A mission or match normally starts with the track that is set as [`Theme`](/keys/theme/) in the map, or else with one from the playlist. After that, the trigger action [Play music theme...](/mapping/actions/taction-play-music/) and the team mission [Play music...](/mapping/missions/tmission-play-music/) can change the music. The old track fades out, and then the new one starts. When the new one ends, the playlist normally goes on.

```ini title="theme.ini"
[General]
FadeOut=1.5             ; float, seconds of real time, 0 to 60
CrossFade=0             ; float, seconds, 0 to 60, above 0: tracks overlap
```

With a `CrossFade` above `0`, the new track starts immediately. It gets louder while the old one fades out, and both take the time in `CrossFade`.

If the file of the new track is missing, the old one fades out anyway, and the playlist goes on.

After the player has pressed Stop in the sound options, triggers and teams normally can't start any music. This ends when the player starts a track, or with the next mission or match.

An ion storm can also [change the music](/systems/ion-storms/#sound-and-music) until it is over.

## Sound options

During a mission or match, the sound options show the tracks of the playlist, with buttons to play and stop them. The boxes "Shuffle" and "Repeat" are saved in `sun.ini`:

```ini title="sun.ini"
[Audio]
IsScoreShuffle=yes      ; boolean, random order
IsScoreRepeat=no        ; boolean, repeats the current track
```

In the sound options, switching one on switches the other off. If both are `yes` in `sun.ini`, the current track repeats.

The volume of the music is one of the [game options](/systems/game-options/). While the player is in another window, the music pauses.

## Menus and screens

The game looks for these tracks by their ID:

| Where | Track |
| --- | --- |
| Main menu | `INTRO` |
| Classic main menu while Firestorm is running | `FSMENU`, or `INTRO` if there is no `FSMENU` |
| [Map selection](/formats/mapsel-ini/) after a mission | `MAPS` |
| Map selection after a mission with [`RequiredAddOn=1`](/keys/requiredaddon-scenarios/) | `FSMAP` |
| Score screen after a won campaign mission | `SCORE` |
| Credits | `MADRAP` |
| [Ion storm](/systems/ion-storms/#sound-and-music) | `IONSTORM`, unless there is a playable sound with this name |

Set [`Repeat=yes`](/keys/repeat/) on the tracks of the menu, the map selection and the score screen, or the music usually stops when the track ends. With [`Normal=no`](/keys/normal/), they don't come up in the playlist.

If there is a `GMENU.MIX`, the game shows a main menu with pictures. Its pages have their settings in `newmenu.ini`, a file in this archive, and a copy in the game folder replaces it. Set the track of each page as `Theme` in its section: `[MainMenu]`, `[TiberianSunMenu]` or `[FirestormMenu]`. Without `Theme`, even the Firestorm page plays `INTRO`.

The score screen of skirmish and multiplayer matches and the screens after a lost mission have no track.
