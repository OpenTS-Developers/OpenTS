---
title: Animations
summary: "How to add animations such as explosions and smoke, and set their frames, speed, artwork, sound, damage and trails."
category: rendering-presentation
keys:
  - AltPalette
  - Damage
  - DemandLoad
  - DetailLevel
  - End
  - FlameDamage2
  - Flat
  - Image
  - LoopCount
  - LoopEnd
  - LoopStart
  - NewTheater
  - Next
  - Normalized
  - PingPong
  - RandomLoopDelay
  - RandomRate
  - Rate
  - Report
  - Reverse
  - ShouldFogRemove
  - ShouldUseCellDrawer
  - Start
  - Surface
  - Theater
  - Tiled
  - TrailerAnim
  - TrailerSeperation
  - Translucency
  - TranslucencyDetailLevel
  - Translucent
  - UseNormalLight
  - YDrawOffset
  - YSortAdjust
related:
  - type: system
    id: building-animations
  - type: system
    id: debris
  - type: system
    id: destruction-and-debris
  - type: system
    id: warheads
  - type: system
    id: particle-systems
  - type: format
    id: shp
---

Explosions, fires, smoke, muzzle flashes and the moving parts of buildings are animations.

## New animations

To add an animation, enter it in the list in `rules.ini`, and give it a section with the same name in `art.ini`:

```ini title="rules.ini"
[Animations]
; after the original entries
900=SOMEANIM
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Image=                  ; filename, without extension, default is SOMEANIM
DemandLoad=no           ; boolean, yes: SHP can be a loose file or in any archive
```

The SHP file has to be in a [cached archive](/formats/mix/#caching), such as an `ECACHE` archive. With `DemandLoad=yes`, it can also be in any other archive or a loose file. All frames of the file belong to the animation: there is normally no second half with shadows as for units and buildings.

`Image` only sets the file. Nearly all other settings come from the section of the animation itself, so several animations can use the same file with different settings. The settings only work in `art.ini`, not in `rules.ini` or a map.

This explosion uses an original file:

```ini title="art.ini"
[BIGBLAST]              ; example animation
Image=TWLT100
Rate=450
Translucent=yes
UseNormalLight=yes
Report=EXPNEW10
```

To make an animation appear in the game, set it as the [`Anim`](/keys/anim/) of a weapon, in the [`AnimList`](/keys/animlist/) of a warhead or as an [animation of a building](/systems/building-animations/), for example. In a mission, you can also use the trigger action [Play Anim At](/mapping/actions/taction-play-anim/).

## Frames

An animation normally plays all frames of its SHP file once. You can also use only some of them:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Start=0                 ; integer, first frame, counted from 0
End=                    ; integer, number of frames, default is all in the file
```

`End` isn't the number of the last frame: `Start=10` and `End=5` play frames 10 to 14. If `Start` is above `0`, set `End` too, unless the animation loops without end.

### Loops

An animation can play several times or loop without end:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
LoopCount=0             ; integer, how many times it plays, -1 is endless
LoopStart=0             ; integer, first frame of the loop
LoopEnd=                ; integer, last frame of the loop + 1, default is End
RandomLoopDelay=0,0     ; two integers, game frames, 0 or more, random pause
```

`LoopStart` and `LoopEnd` are numbers of frames in the file, not counted from `Start`. If `Start` is above `0`, set both of them. This animation loops frames 24 to 47, the second half of its file:

```ini title="art.ini"
[NARADR_AD]             ; radar, damaged
Image=NARADR_A
Start=24
LoopStart=24
LoopEnd=48
LoopCount=-1
```

Frames before `LoopStart` only play once, at the beginning. Frames after the loop only play at the end of the last pass.

`RandomLoopDelay` adds a pause between two passes. The animation is invisible during the pause.

### Speed

`Rate=900` shows the next frame of the animation in every game frame, and `Rate=450` in every second one:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Rate=900                ; integer, 1 to 900, frames per 900 game frames
RandomRate=             ; two integers, 1 to 900, higher one first, not Rate
Normalized=no           ; boolean, depends less on the game speed
```

With `RandomRate=450,180`, each animation gets a random speed between these two rates, so that several pieces of debris don't all look the same.

At a faster game speed, animations play faster too. With `Normalized=yes`, the difference is usually smaller.

### Playing backward

An animation can also play backward, or back and forth:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Reverse=no              ; boolean, backward, also set LoopEnd
LoopEnd=                ; integer, for Reverse: number of the last frame
PingPong=no             ; boolean, back and forth without end, also set End
End=                    ; integer, for PingPong: number of frames minus 1
```

For a file with 20 frames, that is `19` in both cases. Don't set `Start` with `Reverse=yes`, or `LoopCount` with `PingPong=yes`.

Use `PingPong=yes` only for animations that are removed together with something else, such as those of a building.

### Next animation

When an animation ends, it can turn into another one at the same place, such as an explosion into smoke:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Next=                   ; AnimType, one with Start=0
```

The next animation plays with its own frames, speed and sound.

## Theater artwork

An animation can use a different file in each theater. Set one of these:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Theater=no              ; boolean, different extensions
NewTheater=no           ; boolean, different second letters
```

| Setting | File in temperate | File in snow |
| --- | --- | --- |
| `Theater=yes` | `SOMEANIM.TEM` | `SOMEANIM.SNO` |
| `NewTheater=yes` on `GAFLAG` | `GTFLAG.SHP` | `GAFLAG.SHP` |

`NewTheater` only works if the second letter of the file name is already the letter of a theater, such as `T` or `A`. For other theaters, the extension is set by [`Suffix`](/keys/suffix/#scope-theater), and the letter by [`ImageLetter`](/keys/imageletter/).

If the animation has an `Image` with another name, set `Theater` or `NewTheater` in the section with that name.

If the file for a theater is missing, the game uses the `.SHP` with the name of the animation. With [`DemandLoad=yes`](/keys/demandload/#scope-animtype), the animation is invisible instead.

## Palette

Animations normally use `ANIM.PAL`. An animation that is set on a building, such as [`ActiveAnim`](/keys/activeanim/), uses the unit palette with the owner's remap instead:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
ShouldUseCellDrawer=yes ; boolean, no to use ANIM.PAL on a building
AltPalette=no           ; boolean, yes to use the unit palette elsewhere
```

If a building has an animation that was drawn for `ANIM.PAL`, such as an explosion or a flame, set `ShouldUseCellDrawer=no`, or its colors are wrong.

### Brightness

Animations are normally as bright as the place where they play: darker at night or in an ion storm, and brighter next to a light. Explosions and fire look better if they are always equally bright:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
UseNormalLight=no       ; boolean, yes to ignore darkness and lights
```

## Translucency

An animation can fade out while it plays, or be equally translucent all the time:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Translucent=no          ; boolean, fades out in steps
Translucency=0          ; integer, 25, 50 or 75 percent, without Translucent
TranslucencyDetailLevel=0 ; integer, 0 to 2, solid at lower detail settings
```

`Translucent=yes` begins solid. The animation then gets 25%, 50% and finally 75% translucent.

When a building cloaks, its animations fade with it, except those with `Translucent=yes` or a `Translucency`.

### Detail level

Players can set the [detail](/keys/detaillevel/#scope-client-settings) of the game to low, medium or high. You can hide an animation at the lower settings, so that the game runs faster there:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
DetailLevel=0           ; integer, 0 to 2, lowest setting that shows it
```

A hidden animation still has its sound, damage and trail.

## Drawing order

An animation is normally drawn above all units on the ground, as for an explosion. Animations on the ground, such as fires, need `Surface=yes`, or units that stand in front of them are drawn behind them:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Surface=no              ; boolean, sorted among units by its position
Flat=no                 ; boolean, lies on the ground, such as a shock wave
YSortAdjust=0           ; integer, leptons, higher is further in front
YDrawOffset=0           ; integer, pixels, moves only the picture down
```

`YSortAdjust` changes what the animation is drawn above and behind, but not where it appears. `YDrawOffset` does the opposite.

## Beams

`Tiled=yes` repeats the picture upward to the top of the screen, such as for the beam of an ion cannon:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Tiled=no                ; boolean
```

Draw all frames equally high and without an empty border above or below, or the beam has gaps or overlaps. It always uses `ANIM.PAL`.

## Fog of war

Players don't see animations that play in the [fog of war](/systems/map-visibility/). You can make an exception, so that an effect is visible there too:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
ShouldFogRemove=yes     ; boolean, no to show it in the fog
```

## Sound

An animation can play a sound when it starts:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Report=                 ; VocType
RandomLoopDelay=0,0     ; two integers, game frames, repeats the sound
```

In a [loop](/systems/animations/#loops), the sound is only played once, at the beginning. To repeat it with each pass, set a `RandomLoopDelay`. `1,1` is enough, and hides the animation for only one game frame.

## Damage

An animation such as a fire can damage everything around it while it plays:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Damage=0                ; float, for each frame of the animation
```

```ini title="rules.ini"
[CombatDamage]
FlameDamage2=           ; WarheadType, required, for all animations except INVISO
```

Fractions add up: with `Damage=0.1`, the animation does 1 point of damage at the start, and another about every 10 frames that it plays.

The damage also hurts units and buildings of the player who caused the animation, and nobody gets experience for it. An animation from the trigger action [Play Anim At](/mapping/actions/taction-play-anim/) doesn't do this damage.

Animations that are thrown through the air work differently: [debris](/systems/debris/) and meteors only do damage when they land, with their own `Warhead`.

## Trails

An animation can have a trail of other animations, such as the smoke behind flying debris:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
TrailerAnim=            ; AnimType, one that ends by itself
TrailerSeperation=0     ; integer, game frames, set it to 1 or more
```

Always set both. `TrailerSeperation` is the time between two pieces of the trail.
