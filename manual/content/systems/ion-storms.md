---
title: Ion storms
summary: "How to start and stop ion storms, what they do to units, and how to change their lightning, sound and lighting."
category: superweapons-special
keys:
  - Ambient
  - AmbientChangeRate
  - AmbientChangeStep
  - Blue
  - Green
  - Ground
  - HunterSeeker
  - IonAmbient
  - IonBlue
  - IonGreen
  - IonGround
  - IonImmune
  - IonLevel
  - IonLightningDamage
  - IonLightningFrequency
  - IonLightningRandomness
  - IonRed
  - IonSensitive
  - IonStormVolume
  - IonStormWarhead
  - IonStormWarning
  - Level
  - LightningRod
  - LightningSound
  - MetallicDebris
  - Red
  - UseIonStorms
related:
  - type: action
    id: TACTION_ION_STORM_START
  - type: action
    id: TACTION_ION_STORM_STOP
  - type: action
    id: TACTION_ION_LIGHTNING_STRIKE
  - type: action
    id: TACTION_SET_AMBIENT_LIGHT
  - type: mission
    id: TMISSION_ION_STORM_START
  - type: mission
    id: TMISSION_ION_STORM_END
  - type: system
    id: emp-pulse
  - type: internal
    id: locomotion
---

An ion storm affects the whole map and all players:

- [Lightning](/systems/ion-storms/#lightning) damages units and buildings.
- Aircraft and jumpjets [can't fly](/systems/ion-storms/#units), and hover units can't move.
- The radar is off, even with [`FreeRadar=yes`](/keys/freeradar/).
- The map can have [other colors](/systems/ion-storms/#lighting), and [other music](/systems/ion-storms/#sound-and-music) plays.

Only triggers and teams can start an ion storm. On random maps, [`UseIonStorms=yes`](/keys/useionstorms/) adds the triggers for it.

## Starting and stopping

| | Trigger action | Team mission |
| --- | --- | --- |
| Start | [Ion Storm start...](/mapping/actions/taction-ion-storm-start/), with the length in **seconds** at 15 fps | [Ion storm start in...](/mapping/missions/tmission-ion-storm-start/), with the length in **frames**, or `-1` for a storm that lasts until you stop it |
| Stop | [Ion Storm stop...](/mapping/actions/taction-ion-storm-stop/) | [Ion storm end](/mapping/missions/tmission-ion-storm-end/) |

Before the storm starts, players get a warning, and EVA normally repeats it every 15 seconds:

```ini title="rules.ini"
[General]
IonStormWarning=31      ; integer, seconds at 15 fps, 0 or more
```

The warning isn't part of the storm's length. You can't stop a storm during the warning.

While a storm is running, you can't start another one or make it longer.

## Lightning

During an ion storm, lightning strikes at random and causes an [explosion](/systems/warheads/#explosion-damage):

```ini title="rules.ini"
[General]
IonLightningFrequency=25 ; float, percent per frame, without %, 0 is off
IonLightningRandomness=75 ; integer, percent that strikes random cells
IonLightningDamage=500  ; integer, 1 or more
IonStormWarhead=        ; WarheadType with an AnimList, required

[AudioVisual]
LightningSound=         ; VocType

[SOMETECHNO]            ; TechnoType
LightningRod=no         ; boolean, yes to attract lightning, not for aircraft
```

Lightning that doesn't strike a random cell is aimed at a random unit or building of any player. It is never aimed at aircraft, but an aircraft on the ground can be damaged when lightning strikes next to it.

Units with [`Immune=yes`](/keys/immune/) and units in a team with [`IonImmune=yes`](/keys/ionimmune/) aren't damaged by lightning.

The color and shape of the lightning can't be changed.

For a single strike at a waypoint, use the trigger action [Lightning strike at...](/mapping/actions/taction-ion-lightning-strike/). It uses the same damage, warhead and sound, and it also works without an ion storm.

## Units

| Unit | During an ion storm |
| --- | --- |
| Aircraft in the air | Crash when the storm starts, with everyone inside |
| Aircraft that fly in as [reinforcements](/systems/aircraft-operations/#reinforcement-aircraft) | Fall to the ground and are destroyed |
| Aircraft on the ground | Can't take off or fire |
| Hover units | Can't move, but can fire. Above water, they are [usually destroyed](/systems/locomotors/#ion-storms-and-emp) |
| Jumpjets in the air | Are destroyed when the storm starts |
| Jumpjets on the ground | Can only walk |

Hunter-seekers aren't affected, and all other units move as usual.

New aircraft are normally placed on the ground near the building that produced them. When the storm ends, aircraft on the ground and hover units work again, and aircraft carry out the move orders that they got during the storm.

## Weapons

Some weapons can be disabled during ion storms:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
IonSensitive=no         ; boolean, yes: can't be fired during ion storms
```

A unit or building with two weapons then uses the other one, if it works against the target.

Aircraft can't fire any weapon during an ion storm, regardless of this setting.

## Sound and music

By default, an ion storm pauses the music and plays the track `IONSTORM` until it ends. This track has to be in the `[Themes]` list of [`theme.ini`](/formats/theme-ini/). Without it, the music continues as usual. If a trigger starts another track during the storm, this track replaces `IONSTORM` and goes on after the storm.

You can also use a sound instead of this track. The music then continues, but not as loud. Add a sound with the name `IONSTORM` to [`sound01.ini`](/formats/sound-ini/):

```ini title="sound01.ini"
[SoundList]
1000=IONSTORM           ; a number that isn't in sound.ini either

[IONSTORM]
Sounds=IONSTORM         ; filename, without extension
Control=LOOP            ; repeats without gaps
```

```ini title="theme.ini"
[General]
IonStormVolume=0.33     ; float, 0 to 1, volume of the music
```

If the game can't find the file of the sound, it plays the track.

## Lighting

A map can have a different brightness and different colors during ion storms. These settings then replace the ones without `Ion`, such as [`Ambient`](/keys/ambient/) and [`Red`](/keys/red/):

```ini title="map file"
[Lighting]
IonAmbient=             ; float, brightness, default is Ambient
IonRed=                 ; float, 0 to 2, default is Red
IonGreen=               ; float, 0 to 2, default is Green
IonBlue=                ; float, 0 to 2, default is Blue
IonGround=0             ; float, darkens everything, set it if you use Ground
IonLevel=0              ; float, brightens hills, set it if you use Level
```

The three colors also apply to units and buildings, while `Red`, `Green` and `Blue` only change the terrain. Colored lights, such as buildings with [`LightRedTint`](/keys/lightredtint/), get the colors of the storm too.

The colors, `IonGround` and `IonLevel` change immediately when the storm starts and ends. The brightness from `IonAmbient` changes slowly, depending on [`AmbientChangeRate`](/keys/ambientchangerate/) and [`AmbientChangeStep`](/keys/ambientchangestep/). A short storm can end before the map is as dark as `IonAmbient`.
