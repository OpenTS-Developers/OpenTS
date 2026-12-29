---
title: Building artwork
summary: "How to set up the images, animations and doors of a building, and which frames their files need."
category: buildings-economy
keys:
  - Image
  - DemandLoad
  - ExtraLight
  - TerrainPalette
  - NormalZAdjust
  - ZShapePointMove
  - Bib
  - BibShape
  - Height
  - ActiveAnim
  - ActiveAnimDamaged
  - ActiveAnimX
  - ActiveAnimY
  - ActiveAnimZAdjust
  - ActiveAnimYSort
  - ActiveAnimPowered
  - ActiveAnimPoweredLight
  - ActiveAnimTwo
  - ActiveAnimTwoDamaged
  - ActiveAnimTwoX
  - ActiveAnimTwoY
  - ActiveAnimTwoZAdjust
  - ActiveAnimTwoYSort
  - ActiveAnimTwoPowered
  - ActiveAnimTwoPoweredLight
  - ActiveAnimThree
  - ActiveAnimThreeDamaged
  - ActiveAnimThreeX
  - ActiveAnimThreeY
  - ActiveAnimThreeZAdjust
  - ActiveAnimThreeYSort
  - ActiveAnimThreePowered
  - ActiveAnimThreePoweredLight
  - ActiveAnimFour
  - ActiveAnimFourDamaged
  - ActiveAnimFourX
  - ActiveAnimFourY
  - ActiveAnimFourZAdjust
  - ActiveAnimFourYSort
  - ActiveAnimFourPowered
  - ActiveAnimFourPoweredLight
  - SpecialAnim
  - SpecialAnimDamaged
  - SpecialAnimX
  - SpecialAnimY
  - SpecialAnimZAdjust
  - SpecialAnimYSort
  - SpecialAnimPowered
  - SpecialAnimPoweredLight
  - SpecialAnimTwo
  - SpecialAnimTwoDamaged
  - SpecialAnimTwoX
  - SpecialAnimTwoY
  - SpecialAnimTwoZAdjust
  - SpecialAnimTwoYSort
  - SpecialAnimTwoPowered
  - SpecialAnimTwoPoweredLight
  - SpecialAnimThree
  - SpecialAnimThreeDamaged
  - SpecialAnimThreeX
  - SpecialAnimThreeY
  - SpecialAnimThreeZAdjust
  - SpecialAnimThreeYSort
  - SpecialAnimThreePowered
  - SpecialAnimThreePoweredLight
  - ProductionAnim
  - ProductionAnimDamaged
  - ProductionAnimX
  - ProductionAnimY
  - ProductionAnimZAdjust
  - ProductionAnimYSort
  - PreProductionAnim
  - PreProductionAnimDamaged
  - PreProductionAnimX
  - PreProductionAnimY
  - PreProductionAnimZAdjust
  - PreProductionAnimYSort
  - AnimIdle
  - AnimActive
  - AnimAux1
  - AnimAux2
  - DeployingAnim
  - DoorAnim
  - DoorStages
  - DamagedDoor
  - UnderDoorAnim
  - Buildup
  - BuildupTime
  - DemandLoadBuildup
  - Normalized
related:
  - type: system
    id: building-turrets
  - type: system
    id: weapons
  - type: system
    id: base-adjacency
  - type: system
    id: walls-and-gates
  - type: system
    id: unit-artwork
  - type: system
    id: power
  - type: system
    id: repair
  - type: system
    id: production
  - type: format
    id: shp
---

A building needs an SHP file with its image. Animations, a buildup, a door or a [turret](/systems/building-turrets/) are optional. Most of the settings are read from the section of the building in `art.ini`. If the building has an [`Image`](/keys/image/) in `rules.ini`, use the section with that name in `art.ini`.

## Building image

The SHP file has the same name as the section, unless you set another one:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
Image=                  ; filename, without extension, default is SOMEIMAGE
DemandLoad=no           ; boolean, yes: SHP can be a loose file or in any archive
```

The first half of the file contains the images, and the second half their shadows in the same order. A simple building has four frames:

| Frame | What it shows |
| --- | --- |
| `0` | The building |
| `1` | The damaged building, at [yellow health](/keys/conditionyellow/) or below |
| `2` | Shadow of frame `0` |
| `3` | Shadow of frame `1` |

Always include the damaged frame, even if it's only a copy, or the damaged building shows its shadow instead. A main image [with animations](/systems/building-animations/#animated-main-image) has more frames, and [gates](/systems/walls-and-gates/#gate-artwork) have a different order.

The game draws the main image, the bib and the doors centered on the same point. If all of them have the same canvas size, they fit together.

### Loose files

The game only finds the SHP files of buildings in [cached archives](/formats/mix/#caching), such as `ECACHE` archives. `DemandLoad=yes` changes this for the main image, and [`DemandLoadBuildup=yes`](/keys/demandloadbuildup/) for the buildup. There is no such setting for the bib and the doors. Voxel models can always be loose files or in any archive.

### Theaters

If the second letter of a filename is the letter of a theater, the game replaces it with the letter of the current one. With `GACNST`, it loads `GTCNST.SHP` in temperate and `GACNST.SHP` in snow. Make one file for each theater, or a single file whose second letter doesn't stand for any theater.

This applies to the main image, the buildup, the bib and the doors, even without [`NewTheater=yes`](/keys/newtheater/). With [`Theater=yes`](/keys/theater/), the main image has the extension of the theater instead, such as `.TEM`.

## Lighting and depth

A building is normally remapped to its owner's color and as bright as the ground it stands on. These settings change that, and what is drawn in front of the building:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
ExtraLight=0            ; integer, 100 is 10% brighter, negative is darker
TerrainPalette=no       ; boolean, uses the theater palette
NormalZAdjust=0         ; integer, negative is closer to the viewer
ZShapePointMove=0,0     ; X,Y, pixels, moves the depth shape
```

None of them changes the [animations](/systems/building-animations/#building-animations) on the building.

The depth shape is invisible and determines which parts of the building are in front of a unit next to it. All buildings use the same one, but only if the frames of their main image are [compressed](/formats/shp/) in the SHP file. If units are drawn above a part that should hide them, try a lower `NormalZAdjust` first.

## Bib

A bib is the ground that belongs to a building, such as the ramp of a war factory. It is drawn flat on the ground, below units:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
BibShape=               ; filename, without extension, SHP
```

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Bib=no                  ; boolean, vehicles can drive onto the edge
```

The SHP has the same frames as the [main image](/systems/building-animations/#building-image). It isn't drawn while the building plays its [buildup](/systems/building-animations/#construction-animation), so the buildup has to show the ground too.

`Bib=yes` works without a `BibShape`. It opens the cells along the lower right edge of the foundation to vehicles. A refinery that is three or more cells wide needs it, so that harvesters can get to the [dock cell](/systems/harvesting/#dock-cell), except with [`Foundation=3x3Refinery`](/keys/foundation/).

## Building animations

Up to four animations can play on a building all the time, such as smoke, lights or moving parts:

```ini title="art.ini"
[SOMEBUILDING]
ActiveAnim=             ; AnimType from [Animations], up to 15 characters
ActiveAnimDamaged=      ; AnimType, if damaged, default is ActiveAnim
ActiveAnimX=0           ; integer, pixels to the right, negative is left
ActiveAnimY=0           ; integer, pixels down, negative is up
ActiveAnimZAdjust=0     ; integer, -128 to 127, negative is closer
ActiveAnimYSort=0       ; integer, leptons, -128 to 127, needs Surface=yes

[SOMEANIM]              ; the animation in ActiveAnim
LoopCount=0             ; integer, set it to -1 to loop forever
```

`ActiveAnimTwo`, `ActiveAnimThree` and `ActiveAnimFour` have the same settings, such as `ActiveAnimTwoX`. If you need more than four animations, use the [special animations](/systems/building-animations/#power).

The animations start when the building is finished. Without `LoopCount=-1`, an animation ends after a while, and normally only starts again when the building is repaired.

`X` and `Y` move the animation from the point where the main image is drawn. You don't need them if the SHP files of both have the same canvas size.

A negative `ZAdjust` draws the animation in front of the building, a positive one behind it. If the animation has [`Surface=yes`](/keys/surface/), it is also sorted among the units and buildings on the ground: a higher `YSort` draws it above more of them.

Unlike the main image, the animation needs no shadow frames. If its SHP has shadow frames, set [`End`](/keys/end/) to the number of the other frames, or the shadow frames are played too.

The damaged animation replaces the normal one at [yellow health](/keys/conditionyellow/) or below. Without a normal one, the damaged one doesn't appear when the building is damaged. Give it the same number of frames as the normal one, because it continues at the frame where the other one was.

## Power

Low power can freeze or remove the animations of a building:

```ini title="art.ini"
[SOMEBUILDING]
ActiveAnimPowered=yes       ; boolean, freezes during low power
ActiveAnimPoweredLight=no   ; boolean, needs ActiveAnimPowered=no
SpecialAnimPowered=yes      ; boolean, as above, for SpecialAnim
SpecialAnimPoweredLight=no  ; boolean, as above, for SpecialAnim
```

The numbered animations have the same settings, such as `ActiveAnimTwoPowered`. The two settings of an animation work together:

| `ActiveAnimPowered` | `ActiveAnimPoweredLight` | During low power, the animation |
| --- | --- | --- |
| `yes` | `yes` or `no` | Freezes, and continues when there is enough power |
| `no` | `yes` | Disappears, and starts again when there is enough power |
| `no` | `no` | Plays as usual |

This only happens on [buildings that need power](/systems/power/#buildings-that-need-power): they have `Powered=yes`, a negative `Power` and `TogglePower=yes`. On these buildings, the production, turret and upgrade animations freeze too.

An EMP also freezes animations with `ActiveAnimPowered=yes`, even if the building doesn't need power.

Set `LoopCount=-1` on an animation that disappears during low power. Otherwise, it starts again whenever the game checks the player's power and there is enough, such as when a building is damaged. It can already play during the buildup.

You can also use the three special animations as additional animations on any building except service depots and firestorm walls. Set `SpecialAnimPowered=no` and `SpecialAnimPoweredLight=yes` for the first one, `SpecialAnimTwoPowered=no` and `SpecialAnimTwoPoweredLight=yes` for the second, and so on. A [silo](/systems/harvesting/#silos) uses `SpecialAnim` to show how full it is, so only the other two are free there. If the building has another [`Image`](/keys/image/) in `rules.ini`, `SpecialAnim` is read from the section of that image, but these two settings from a section with the building's own name.

## Production animations

Factories, refineries and service depots can play animations while they work:

```ini title="art.ini"
[SOMEBUILDING]
PreProductionAnim=          ; AnimType from [Animations], up to 15 characters
PreProductionAnimDamaged=   ; AnimType, default is PreProductionAnim
PreProductionAnimX=0        ; integer, pixels to the right
PreProductionAnimY=0        ; integer, pixels down
PreProductionAnimZAdjust=0  ; integer, -128 to 127, negative is closer
PreProductionAnimYSort=0    ; integer, leptons, -128 to 127, needs Surface=yes
ProductionAnim=             ; AnimType from [Animations], up to 15 characters
ProductionAnimDamaged=      ; AnimType, default is ProductionAnim
ProductionAnimX=0           ; integer, pixels to the right
ProductionAnimY=0           ; integer, pixels down
ProductionAnimZAdjust=0     ; integer, -128 to 127, negative is closer
ProductionAnimYSort=0       ; integer, leptons, -128 to 127, needs Surface=yes
```

The position and the drawing order work as for [`ActiveAnim`](/systems/building-animations/#building-animations). When the animations play depends on the building:

| Building | `PreProductionAnim` | `ProductionAnim` |
| --- | --- | --- |
| [`ConstructionYard=yes`](/keys/constructionyard/) | While the buildup of a new building plays | When this buildup is finished |
| Refinery | When a harvester starts to unload | With [`Refinery=yes`](/keys/refinery/), when the harvester is empty |
| War factory with [`WeaponsFactory=yes`](/keys/weaponsfactory/) | Never | When the door starts to open |
| Other factories for vehicles or infantry | Never | When the unit comes out |
| Service depot | Never | [During the repair](/systems/building-animations/#service-depot-animations) |

An animation normally plays only once. Two of these have to repeat until the work is done, so set [`LoopCount=-1`](/keys/loopcount/) on them: the `PreProductionAnim` of a Construction Yard and the `ProductionAnim` of a service depot. The game removes them at the end.

Don't set `LoopCount=-1` on the others, because the game doesn't remove them, so they would never stop. A harvester would also never leave the refinery, because it waits for the `ProductionAnim` to end.

If the building has another [`Image`](/keys/image/) in `rules.ini`, the animations are read from the section of that image, but `X`, `Y`, `ZAdjust` and `YSort` from a section with the building's own name. It is easier to do without this `Image`.

If the building is damaged, the start of a production animation switches all animations on it, including `ActiveAnim`, to the normal version. This normally lasts until the building is hit or repaired again. This doesn't happen on a Construction Yard.

## Service depot animations

A building with [`UnitRepair=yes`](/keys/unitrepair/) plays three animations one after another when it repairs a unit:

```ini title="art.ini"
[SOMEBUILDING]
SpecialAnim=            ; AnimType, when the repair starts
SpecialAnimTwo=         ; AnimType, during the repair, needs SpecialAnim
SpecialAnimThree=       ; AnimType, when the repair ends
SpecialAnimDamaged=     ; AnimType, if damaged, default is SpecialAnim
SpecialAnimX=0          ; integer, pixels to the right, negative is left
SpecialAnimY=0          ; integer, pixels down, negative is up
SpecialAnimZAdjust=0    ; integer, -128 to 127, negative is closer
SpecialAnimYSort=0      ; integer, leptons, -128 to 127, needs Surface=yes
```

`SpecialAnimTwo` and `SpecialAnimThree` have the same settings, such as `SpecialAnimTwoX`. The position and the drawing order work as for [`ActiveAnim`](/systems/building-animations/#building-animations).

1. When the repair starts, `SpecialAnim` and [`ProductionAnim`](/keys/productionanim/) start, and [`ActiveAnim`](/keys/activeanim/) disappears.
2. When `SpecialAnim` is over and the repair still continues, `SpecialAnimTwo` starts.
3. `SpecialAnimTwo` and `ProductionAnim` disappear when the unit is repaired, when it leaves the service depot or when its owner can't pay for the next step. `SpecialAnimThree` starts, and `ActiveAnim` comes back.

Set `LoopCount=-1` on `SpecialAnimTwo`, so that it plays until the repair ends. The other two must not loop forever: `SpecialAnimTwo` would never start, and `SpecialAnimThree` would never stop.

If the building has another [`Image`](/keys/image/) in `rules.ini`, the animations are read from the section of that image, but `X`, `Y`, `ZAdjust` and `YSort` from a section with the building's own name. It is easier to do without this `Image`.

## Animated main image

The main image of a building can play an animation too. This system comes from the first Red Alert, and Tiberian Sun hardly uses it. Normally use an [`ActiveAnim`](/systems/building-animations/#building-animations) or a [production animation](/systems/building-animations/#production-animations) instead: they have their own SHP, so the main image doesn't need more frames.

These settings choose the frames of the main image:

```ini title="art.ini"
[SOMEBUILDING]
AnimIdle=0,1,0          ; list of integers: first frame, count, delay
AnimActive=0,1,0        ; list of integers, as above
AnimAux1=0,1,0          ; list of integers, as above
AnimAux2=0,1,0          ; list of integers, as above
```

The first frame of the SHP is `0`. The delay is the number of game frames that each frame is shown. For `AnimIdle`, it changes with the game speed. With `0`, only the first one is shown.

| Setting | Building | When it plays |
| --- | --- | --- |
| `AnimIdle` | All | When none of the others plays |
| `AnimActive` | Construction Yard | While the buildup of a new building plays |
| `AnimActive` | [`UnitReload=yes`](/keys/unitreload/) | While it reloads a unit |
| `AnimActive` | [`NukeSilo=yes`](/keys/nukesilo/) | While the silo opens |
| `AnimAux1` | `NukeSilo=yes` | While the silo is open, until the missile starts 14 game frames later |
| `AnimAux2` | `NukeSilo=yes` | While the silo closes, for 6 game frames |

Don't animate the main image of a building with a turret or [`ChargeAnim=yes`](/keys/chargeanim/).

The SHP also needs the damaged frames. For `AnimIdle`, the damaged frame is the one after the normal frame. For the others, add up the first frame and the count of each of the four settings. The highest sum is the distance from a normal frame to its damaged one.

This is the SHP of a building with `AnimIdle=0,1,0` and `AnimActive=2,5,4`. The highest sum is 2 + 5 = 7, so the damaged frame for frame 2 is frame 9:

| Frames | What they show |
| --- | --- |
| 0 | `AnimIdle` |
| 1 | `AnimIdle`, damaged |
| 2 to 6 | `AnimActive` |
| 7 and 8 | Never shown, can be empty |
| 9 to 13 | `AnimActive`, damaged |
| 14 to 27 | Shadows of frames 0 to 13, in the same order |

## Construction animation

The buildup plays when a building is placed, and backward when it is sold or undeploys:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
Buildup=                ; filename, without extension, up to 15 characters
DemandLoadBuildup=no    ; boolean, yes: SHP can be a loose file or in any archive
```

```ini title="rules.ini"
[General]
BuildupTime=.05         ; float, minutes at 15 fps, for all buildings
```

The SHP has to be in a [cached archive](/formats/mix/#caching), such as an `ECACHE` archive. With `DemandLoadBuildup=yes`, it can also be in any other archive or a loose file.

The first half of the SHP contains the images, at least two, and the second half their shadows. There are no damaged frames. A buildup with more images hardly takes longer, because each one is shown for a shorter time. Use at most `BuildupTime` × 900 images, which is the length in game frames.

Without a buildup, the building is finished immediately, and normally it can't be sold or undeploy.

The animations and the turret of the building normally appear at the end of the buildup. Draw the turret into the last images, or it appears suddenly. [`StartFacing`](/keys/startfacing/) sets the direction in which it points then.

[Gates](/systems/walls-and-gates/#gate-artwork) have a different number of images.

## Factory doors

A war factory ([`WeaponsFactory=yes`](/keys/weaponsfactory/) and [`Factory=UnitType`](/keys/factory/)) can open a door when a vehicle drives out:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
DoorAnim=               ; filename, without extension, door
DoorStages=0            ; integer, frames to open the door, set it above 0
DamagedDoor=no          ; boolean, yes if DoorAnim has damaged frames
UnderDoorAnim=          ; filename, without extension, inside of the factory
DeployingAnim=          ; filename, without extension, replaces the main image
```

The vehicle is drawn between the door and the inside of the factory. If the main image has no opening, use a `DeployingAnim` that has one.

These files are only visible while a vehicle drives out. Draw the closed door into the main image too.

| File | Frames in the first half, before their shadows |
| --- | --- |
| `DoorAnim` | `DoorStages` frames, from closed to open. With `DamagedDoor=yes`, the same number of damaged ones follows |
| `UnderDoorAnim` | One undamaged and one damaged |
| `DeployingAnim` | The same as in the [main image](/systems/building-animations/#building-image) |

When the door closes, its frames play backward. [`DeployTime`](/keys/deploytime/) sets how long it takes to open, and again to close. Set it above `0`, or the door doesn't move.
