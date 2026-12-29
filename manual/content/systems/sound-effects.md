---
title: Sound effects
summary: "How to add sounds, change how loud they are and how far they can be heard, and choose the sounds of the menus."
category: audio-speech
keys:
  - Attack
  - Channels
  - Control
  - CreditTicks
  - Decay
  - Delay
  - FShift
  - GameClosed
  - GameForming
  - GenericBeep
  - GenericClick
  - IncomingMessage
  - Limit
  - Loop
  - LoopLimit
  - MinVolume
  - OptionsChanged
  - PlayerJoined
  - PlayerLeft
  - Priority
  - Range
  - ScoldSound
  - Sounds
  - SystemError
  - Type
  - Volume
  - VShift
related:
  - type: format
    id: sound-ini
  - type: format
    id: aud
  - type: system
    id: eva-speech
  - type: system
    id: music
  - type: system
    id: animations
---

Shots, explosions, the answers of units and the clicks in menus are sound effects. This page is about their settings in [`sound.ini`](/formats/sound-ini/). EVA and music have separate files and settings.

## New sounds

To add a sound, put its [audio file](/systems/sound-effects/#audio-files) into the game folder or an archive, and enter its name at the end of `[SoundList]`. The section with its settings is optional:

```ini title="sound01.ini"
[SoundList]
; after the original entries
1000=SOMESOUND          ; a number that isn't in sound.ini either

[SOMESOUND]
Sounds=                 ; filenames, without extension, default is SOMESOUND
Volume=1.0              ; float, 0 to 1 or percent without the % sign
```

If your mod has no `sound01.ini`, use `sound.ini`. Don't add sounds anywhere else in the [list](/formats/sound-ini/#soundlist), or triggers in existing maps play the wrong ones.

Then set the sound where you want to hear it, such as in the [`Report`](/keys/report/#scope-weapontype) of a weapon:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Report=SOMESOUND        ; list of VocTypes
```

## Several samples

A sound can have several audio files, called samples, so that it doesn't always sound the same:

```ini title="sound.ini"
[SOMESOUND]
Sounds=                 ; filenames, with spaces between them
Control=NORMAL          ; RANDOM, SEQUENTIAL or ALL. NORMAL plays the first
FShift=0                ; one or two integers, percent, random pitch change
VShift=0                ; one or two integers, percent, randomly quieter
```

`Control=RANDOM` plays a random sample each time. With `SEQUENTIAL`, the samples take turns, and with `ALL`, they are played one after another each time.

A weapon can also have several sounds in its [`Report`](/keys/report/#scope-weapontype), but then each unit normally uses the same one for all its shots. For a random sample with every shot, use a single sound with `Control=RANDOM`:

```ini title="sound.ini"
[RAILSHOT]              ; example sound
Sounds=RAILSHOT1 RAILSHOT2 RAILSHOT3
Control=RANDOM
```

## Distance

The sound of a weapon, building or animation normally comes from its place on the map. Normally, all players hear it at full volume while this place is in their view. Outside the view, it gets quieter with the distance:

```ini title="sound.ini"
[SOMESOUND]
Range=28                ; integer, cells outside the view until it is silent
Type=SCREEN             ; SCREEN, LOCAL, GLOBAL, SHROUD or SHROUDED
MinVolume=0             ; float, for Type=GLOBAL, set it to .05 or more
```

For a sound that can be heard on the whole map, set both `Type=GLOBAL` and a `MinVolume`.

The sound comes from the place where it started, even if its unit drives on. While it plays, its volume changes when the player scrolls. Once it is too far away to be heard, it stops, and doesn't continue when the player scrolls back. Only an endless loop of the trigger action [Play Sound Effect At...](/mapping/actions/taction-play-sound-at/) starts again.

Most interface sounds, the answers of units to orders and the trigger action [Play sound effect...](/mapping/actions/taction-play-sound/) don't have a place. They have the same volume everywhere, and these settings have no effect on them.

## Loops

A sound can repeat itself a few times or without end:

```ini title="sound.ini"
[SOMESOUND]
Control=NORMAL          ; LOOP repeats it, PREDELAY starts with a pause
Loop=0                  ; integer, how many times it plays, 0 is endless
LoopLimit=0             ; integer, other name for Loop
Delay=0                 ; one or two integers, milliseconds, or floats, seconds
```

**An endless loop doesn't stop when its unit, building or animation is gone.** It plays until the player scrolls far enough away. Without a place on the map, it normally plays until another map is loaded. So set `Loop` to a number above `0` for weapons, units, buildings and animations.

Use endless loops for the trigger action [Play Sound Effect At...](/mapping/actions/taction-play-sound-at/), such as for a waterfall, and for the sound of an [ion storm](/systems/ion-storms/#sound-and-music). For a building that makes a noise all the time, give one of its animations a [sound that is repeated](/systems/animations/#sound).

## Attack and decay

A sound can have samples that are only played at its beginning, the attack, or at its end, the decay:

```ini title="sound.ini"
[SOMESOUND]
Sounds=                 ; filenames: attack first, decay last
Control=NORMAL          ; ATTACK: has one attack sample, DECAY: one for the end
Attack=                 ; integer, attack samples, default is 1 with ATTACK
Decay=                  ; integer, decay samples, default is 1 with DECAY
```

`Attack` and `Decay` together have to be less than the number of samples in `Sounds`, or both have no effect. The samples between them are the main part of the sound, and only this part loops. This sound plays `ALARMIN`, then `ALARM` four times, then `ALARMOUT`:

```ini title="sound.ini"
[ALARM]                 ; example sound
Sounds=ALARMIN ALARM ALARMOUT
Control=LOOP ATTACK DECAY
Loop=4
```

If there are several attack or decay samples, one of them is chosen at random each time.

A sound that is stopped early normally ends without its decay. That includes endless loops.

## Too many sounds

In a large battle, the game can't play every sound. These settings determine which ones are heard:

```ini title="sound.ini"
[General]
Channels=16             ; integer, 4 to 32, sounds that can play at once

[SOMESOUND]
Limit=3                 ; integer, copies that can play at once, 0 is no limit
Priority=10             ; integer, 0 to 255, higher ones win
Control=NORMAL          ; INTERRUPT replaces older copies, QUEUE waits
```

- **The same sound is already playing as often as its `Limit` allows:** a new copy is only played if it is clearly louder than the quietest one, for example because it is closer to the view. It then replaces that one. With `Control=INTERRUPT`, it can also replace a copy that is equally loud.
- **All channels are in use:** a new sound replaces the one with the lowest `Priority`, if its own is higher. If both are equal, it has to be clearly louder.

A sound has to pass both checks, so a high `Priority` doesn't help against a low `Limit`.

## Audio files

Samples can be `.WAV`, `.OGG` (Vorbis), `.FLAC`, `.MP3` or [`.AUD`](/formats/aud/) files, in mono or stereo.

The game looks for the types in this order, each in its folders and in [all archives](/formats/mix/#search-order). To replace an original sound, a `.WAV` with the same name is enough: `SCOLD8.WAV` is used before `SCOLD8.AUD`, even if only the `.AUD` is a loose file.

Use mono for sounds that come from a place on the map. At the left edge of the view, only the left side of a stereo sample can be heard, and at the right edge only the right one.

A sample can have at most 8 MB after decoding, or it isn't played. For `.AUD` files, the [limit](/formats/aud/#size-limit) is a bit different. `.MP3`, `.OGG` and `.FLAC` files get much larger when they are decoded, so their own size doesn't tell you. Calculate it instead:

```text
bytes = length in seconds × sample rate × channels × 2, at most 8388608
```

At 44100 Hz, that is about 95 seconds in mono and 47 seconds in stereo.

If you don't hear a sound, check the names of its files: the [debug log](/using/debug-logging/) doesn't mention missing ones. After adding a file, restart the game.

## Interface sounds

These sounds belong to the interface and the menus. Only the player concerned hears them:

```ini title="rules.ini"
[AudioVisual]
GenericClick=           ; VocType, buttons in menus, repairing and selling
GenericBeep=            ; VocType, test sound of the volume sliders
ScoldSound=             ; VocType, full build queue, end of a sidebar list
CreditTicks=            ; list of VocTypes: money going up, money going down
IncomingMessage=        ; VocType, every message at the top of the screen
OptionsChanged=         ; VocType, cheat codes in the classic main menu
```

Their volume is set in `sound.ini`, as for any other sound.

A few sounds have a fixed name instead of a setting:

- The sound `Notify` from `[SoundList]` is played while a mission is loading.
- `EMBLEM.AUD` is played when a dialog slides open, and `BLEEP1.AUD` while the text of a mission appears. The game plays these files directly, without `sound.ini`. They have to be real AUD files in a [cached archive](/formats/mix/#caching).

### LAN lobby

These sounds are only played in the LAN lobby of the game itself, not in the lobby of a client:

```ini title="rules.ini"
[AudioVisual]
GameForming=            ; VocType, a game that can be joined appears
GameClosed=             ; VocType, a game in the list can't be joined anymore
PlayerJoined=           ; VocType, a player joins the game being set up
PlayerLeft=             ; VocType, a player leaves the game being set up
SystemError=            ; VocType, joining fails, or the host removes a player
```

Once a player has joined a game, they don't hear `GameForming` or `GameClosed` anymore.
