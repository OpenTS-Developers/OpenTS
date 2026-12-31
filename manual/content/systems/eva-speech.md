---
title: Voices
summary: "How to give units their voices, what the player hears and sees after an order, and how to change what EVA says."
category: audio-speech
keys:
  - GuardSound
  - HarvesterUnderAttackThrottleTime
  - MoveFlash
  - ScatterSound
  - SpeakDelay
  - StopSound
  - VoiceAttack
  - VoiceComment
  - VoiceDie
  - VoiceFeedback
  - VoiceMove
  - VoiceSelect
---

The voices of units are normal [sound effects](/systems/sound-effects/), so you can add as many as you like. EVA's messages are files with fixed names, which you can [replace](/systems/eva-speech/#replacing-messages).

## Unit voices

Units and buildings can answer when the player selects them or gives them an order:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
VoiceSelect=            ; list of VocTypes, when it is selected
VoiceMove=              ; list of VocTypes, most other orders
VoiceAttack=            ; list of VocTypes, orders to attack or heal
```

The game plays a random sound from the list each time. To add a [new sound](/systems/sound-effects/), put its audio file, such as `MYTANK1.WAV`, into the game folder or an [`EXPAND` archive](/formats/mix/), enter its name at the end of `[SoundList]`, and set it on the unit. This tank has two sounds for being selected:

```ini title="sound01.ini"
[SoundList]
; after the original entries
1000=MYTANK1            ; a number that isn't in sound.ini either
1001=MYTANK2
```

```ini title="rules.ini"
[MYTANK]                ; example vehicle
VoiceSelect=MYTANK1,MYTANK2
```

Don't put spaces after the commas, or the game skips the sounds that follow them.

Only the player who selects the unit or gives the order hears the answer. In a group, usually only one unit answers, and if this unit has no voice for the order, the group is silent. Attacks that a unit starts by itself have no voice.

To silence a unit in a map or in `firestrm.ini`, set the list to `none`. An empty line has no effect there.

Unit voices use the volume of the sound effects in the game options, not the volume of speech.

### Hits and deaths

Units and buildings can also say something when they are damaged or destroyed:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
VoiceFeedback=          ; list of VocTypes, a hit takes it below half health
VoiceDie=               ; list of VocTypes, when it is destroyed
```

The game plays a random sound from the list. All of them need an entry in `[SoundList]`, like the [other voices](/systems/eva-speech/#unit-voices).

These voices come from the place of the unit. Normally, all players who look there hear them, even its enemies. Outside the view, they get quieter with the [distance](/systems/sound-effects/).

Vehicles that [sink](/systems/destruction-and-debris/#sinking-ships) can have another voice for that, [`VoiceSinking`](/keys/voicesinking/).

### Infantry comments

Infantry can say something while it has nothing to do, and when it comes out of a building or an aircraft:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
VoiceComment=           ; list of up to 2 VocTypes: idle, coming out
```

The first sound is sometimes played during [idle actions](/systems/capture/#idle-actions). Only the owner hears it, and only while the infantry isn't selected.

The second sound isn't random. It is normally played each time the infantry leaves the building where it was built, a hospital, an armory or an aircraft that transported it. All players who look there can hear it.

Both sounds need an entry in `[SoundList]`, like the [other voices](/systems/eva-speech/#unit-voices).

## Feedback for orders

The game can confirm some orders with a sound or an animation, in addition to the voice of the unit:

```ini title="rules.ini"
[AudioVisual]
MoveFlash=              ; AnimType, where the player clicks to move units
GuardSound=             ; VocType, for the Guard hotkey
ScatterSound=           ; VocType, for the Scatter hotkey
StopSound=              ; VocType, for the Stop Object hotkey
```

Only the player who gives the order sees and hears this. The sound is played once, regardless of how many units are selected, but not if nothing is.

The hotkeys are [Guard](/commands/guardobject/), [Scatter](/commands/scatterobject/) and [Stop Object](/commands/stopobject/). For [Deploy Object](/commands/deployobject/), there is [`DeploySound`](/keys/deploysound/#scope-global-rules).

`none` turns off `MoveFlash`, but not a sound that an earlier file has set. To turn that off in a map or in `firestrm.ini`, use a sound with [`Volume=0`](/keys/volume/#scope-sounds).

## EVA

EVA tells the player about events in the base and in battle. Her messages are played one after another, and a message that is already playing or waiting isn't added again. Up to eight messages can wait. After that, each new one replaces the oldest, but never "Mission accomplished" or "Your mission has failed". These two are also played before all others that are waiting.

Each side has its own files for the same messages, so her voice depends on the side of the player's country. A mission can choose another one with [`SpeechSide`](/keys/speechside/).

### Repeated warnings

EVA repeats some warnings while the problem lasts. You can set how much time has to pass in between:

```ini title="rules.ini"
[AudioVisual]
SpeakDelay=2            ; float, minutes, above 0, varies with the game speed
HarvesterUnderAttackThrottleTime=0 ; float, minutes, varies too
```

`SpeakDelay` applies to:

- "Our base is under attack" and "Our ally is under attack", which are only repeated if there is another hit
- "Low power"
- "Insufficient funds" and "Silos needed", which share the same time, so one of them also delays the other

`HarvesterUnderAttackThrottleTime` only applies to "Harvester under attack".

Other messages ignore both. For attacks on harvesters and for detected enemies, the settings of [radar events](/systems/radar/#radar-events) also limit how often EVA speaks. When the player runs out of money while a service depot repairs one of their units, she says "Insufficient funds" regardless of this time.

### Replacing messages

There are [575 messages](/reference/enums/eva-messages/). Each one is an `.AUD` file with a fixed name, such as `00-I076.AUD` for "Unit ready". To change a message, make a file with the same name:

- **For all sides:** put it into the game folder or an [`EXPAND` archive](/formats/mix/).
- **For one side:** replace the file in the [EVA archive](/formats/mix/#eva-archives) of this side, such as `SPEECH02.MIX` for the second side in `[Sides]`.

The file can also contain WAV, OGG, FLAC or MP3 data, but its name has to end with `.AUD`.

### Messages in missions

Triggers and teams can play any message with [Play speech...](/mapping/actions/taction-play-speech/) and its [team mission](/mapping/missions/tmission-play-speech/). Both need the number of the message.

Many messages of the campaigns only exist for one side, and players of another side don't hear them. To play such a message for everyone, copy its file into the game folder or an `EXPAND` archive.

You can't add new names or numbers. But six messages have a number and no file in the original game, so you can use them for your own:

| Number | File |
| --- | --- |
| `150` | `00-N090.AUD` |
| `151` | `00-N092.AUD` |
| `152` | `00-N094.AUD` |
| `181` | `00-N224.AUD` |
| `182` | `00-N226.AUD` |
| `183` | `00-N228.AUD` |

If you need more, use the trigger action [Play sound effect...](/mapping/actions/taction-play-sound/). A sound effect doesn't wait until EVA has finished.

[`VoxUnitPromoted`](/keys/voxunitpromoted/) and the [voices of superweapons](/systems/superweapons/#cameo-and-eva) need the name of the file instead of the number, without the extension:

```ini title="rules.ini"
[IonCannonSpecial]      ; superweapon
RechargeVoice=00-N090   ; one of the six files from above
```

### Turning EVA off

The trigger action [Disable Speech](/mapping/actions/taction-disable-speech/) blocks all messages whose file name starts with `00-` or `01-`, including those from Play speech. Those that are already playing or waiting continue. Other messages, such as most lines of the characters in the campaigns, are still played. The next mission starts with EVA turned on again.

Players hear no speech if they set its volume to `0` in the [game options](/systems/game-options/) or start the game with [`-XQ`](/using/command-line/#quiet).

### Automatic messages

The game plays these messages by itself. The ones for superweapons that are ready aren't in the table, because they come from [settings](/systems/superweapons/#cameo-and-eva). EVA doesn't say anything when a building of the player is destroyed.

| Number | File | EVA says | When |
| --- | --- | --- | --- |
| `0` | `00-I026` | Mission accomplished | The player wins a mission |
| `1` | `00-I028` | Your mission has failed | The player loses a mission |
| `2` | `00-I064` | Unable to comply, building in progress | The player clicks another building of the same [category](/systems/production/#production-categories) on the sidebar while one is being built |
| `3` | `00-I018` | Construction complete | A building can be placed |
| `4` | `00-I076` | Unit ready | A unit is finished |
| `5` | `00-I032` | New construction options | A new unit or building appears on the sidebar during the game |
| `6` | `00-I016` | Cannot deploy here | There is no room to deploy a vehicle or place a building |
| `8` | `00-I022` | Insufficient funds | The player has a factory for infantry, vehicles or buildings and less than 100 credits, or runs out of money while a service depot repairs one of their units |
| `9` | `00-I012` | Battle control terminated | The player aborts the game |
| `10` | `00-I038` | Reinforcements have arrived | Reinforcements of the player or an ally arrive, but not if they come out of a building |
| `11` | `00-I220` | Canceled | The player cancels a unit or building on the sidebar |
| `12` | `00-I216` | Building | Production of a building, vehicle or aircraft starts or continues |
| `13` | `00-I024` | Low power | [Power is low](/systems/power/#warnings-and-displays) |
| `14` | `00-I082` | Our base is under attack | A building of the player is damaged by an attack |
| `15` | `00-I034` | Primary building selected | The player chooses a primary factory |
| `16` | `00-I074` | Unit lost | A unit of the player is destroyed, normally except crushed infantry, passengers, units with `Insignificant=yes` and vehicles that leave a wreck |
| `17` | `00-I042` | Select target | The player clicks a superweapon that is ready and needs a target |
| `18` | `00-I044` | Silos needed | The player can store more than 50 units of Tiberium, but has space for less than 30 more |
| `19` | `00-I218` | On hold | The player pauses production |
| `20` | `00-I040` | Repairing | A service depot starts to work on a unit |
| `21` | `00-I062` | Training | Production of infantry starts or continues |
| `22` | `00-I068` | Unit armor upgraded | A crate gives units of the player better armor |
| `23` | `00-I070` | Unit firepower upgraded | A crate gives units of the player more firepower |
| `24` | `00-I080` | Unit speed upgraded | A crate makes units of the player faster |
| `25` | `00-I078` | Unit repaired | A service depot or hospital has finished |
| `26` | `00-I228` | Structure sold | The player sells a building or an upgrade |
| `27` | `00-I090` | Harvester under attack | Somebody damages a harvester of the player, but doesn't destroy it |
| `28` | `00-I172` | Cloaked unit detected | A sensor of the player detects a cloaked enemy |
| `29` | `00-I174` | Subterranean unit detected | A sensor of the player detects a subterranean enemy |
| `30` to `36` | `00-I122` to `00-I134`, only even numbers | How many minutes are left: 20, 10, 5, 4, 3, 2 and 1 | The mission timer has this much time left |
| `37` | `00-I226` | Unit sold | The player sells a unit |
| `38` | `00-I056` | Building captured | The player captures a building, or somebody captures one of theirs |
| `39` | `00-I200` | Establishing battlefield control, stand by | A trigger [locks the controls](/mapping/actions/taction-lock-input/) |
| `40` | `00-I176` | Ion storm approaching | Every 15 seconds at 15 fps before an ion storm starts |
| `41` | `00-I178` | Meteor storm approaching | A trigger starts [meteors](/mapping/actions/taction-meteor-shower/) |
| `42` | `00-I198` | New terrain discovered | A trigger [enlarges the map](/mapping/actions/taction-resize-player-view/) |
| `43` | `00-I150` | Missile launch detected | Another player launches a missile from a missile silo |
| `49` | `00-I170` | Firestorm defense offline | The player's firestorm defense turns off |
| `58` | `00-I014` | Building infiltrated | A spy of the player enters a building |
| `59`, `60` | `00-I058`, `00-I060` | Timer started, timer stopped | A trigger starts or stops the mission timer |
| `61` | `00-I118` | Bridge repaired | An engineer of the player repairs a bridge |
| `63`, `64` | `00-I230`, `00-I232` | Building offline, building online | A building of the player is switched off or on |
| `66` | `00-I268` | Player was defeated | Another player is defeated |
| `67`, `68` | `00-I284`, `00-I286` | You are victorious, you have lost | The player wins or loses a skirmish or multiplayer match |
| `71`, `72` | `00-I304`, `00-I306` | Alliance formed, alliance broken | The player forms or ends an alliance in a skirmish or multiplayer match |
| `73` | `00-I308` | Our ally is under attack | A building of an ally is damaged by an attack |
| `312` | `00-I020` | Incoming transmission | A movie on the radar is about to start |
