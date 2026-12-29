---
title: Unit artwork
summary: "Which files and settings a voxel or SHP unit needs, in which order the frames of an SHP go, and how to fix units that are drawn over bridges or cliffs."
category: rendering-presentation
keys:
  - Facings
  - FireAngle
  - FireProne
  - FireUp
  - FiringFrames
  - Image
  - NewTheater
  - Sequence
  - ShadowIndex
  - StandingFrames
  - StartFiringFrame
  - StartStandFrame
  - StartTurretFrame
  - StartWalkFrame
  - Theater
  - TooBigToFitUnderBridge
  - TurretFacings
  - Voxel
  - WalkFrames
  - WalkRate
  - ZFudgeBridge
  - ZFudgeCliff
  - ZFudgeColumn
  - ZFudgeTunnel
related:
  - type: format
    id: shp
  - type: format
    id: vxl-hva
  - type: system
    id: weapons
  - type: system
    id: building-animations
  - type: system
    id: animations
  - type: system
    id: destruction-and-debris
---

## Image files

The `Image` of a unit is the name of its artwork file and of its section in `art.ini`:

```ini title="rules.ini"
[SOMEUNIT]              ; vehicle, infantry or aircraft
Image=          ; filename, without extension, up to 24 characters, default is ID
```

| Unit | Files |
| --- | --- |
| [Voxel vehicle](/systems/unit-artwork/#voxel-models), aircraft | `<Image>.VXL` and `<Image>.HVA` |
| [SHP vehicle](/systems/unit-artwork/#shp-vehicles), [infantry](/systems/unit-artwork/#infantry) | `<Image>.SHP` |

The `.SHP` has to be in a [cached archive](/formats/mix/#caching), such as `PCACHE.MIX`. The game ignores a loose copy. The `.VXL` and `.HVA` can be loose or in any archive.

If a file is missing, the unit is invisible, but it still moves and fights.

### Remap

Units use the unit palette of the current theater, such as `UNITTEM.PAL` in temperate. Colors 16 to 31 of this palette are the remap colors, which are replaced by the owner's color. In an SHP, color 0 is transparent.

### Theaters

Buildings, overlays and other things on the map can have different artwork in each theater. Units can't: they use the same file everywhere.

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of a building, overlay, tree and so on
Theater=no              ; boolean, another extension in each theater
NewTheater=no           ; boolean, another second letter in each theater
```

| Setting | In temperate | In snow |
| --- | --- | --- |
| `Theater=yes` | `TREE01.TEM` | `TREE01.SNO` |
| `NewTheater=yes` | `GTFENC.SHP` | `GAFENC.SHP` |

The extension is the [`Suffix`](/keys/suffix/#scope-theater) of the theater, and the letter is its [`ImageLetter`](/keys/imageletter/). Make a file for every theater that you want to use, or the building or overlay is invisible there. Without [`DemandLoad=yes`](/keys/demandload/), the files have to be in a [cached archive](/formats/mix/#caching). [Animations](/systems/animations/) use another file instead.

## Voxel models

A voxel unit needs a model (`.VXL`) and a motion file (`.HVA`) with the same name:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the unit
Voxel=no                ; boolean, yes: uses a voxel model instead of an SHP
ShadowIndex=0           ; integer, layer of the .VXL that casts the shadow
FireAngle=              ; integer, degrees, idle barrel, default is about 11
```

A vehicle with a [turret](/systems/weapons/#turrets) has up to three models, each with its own `.HVA`:

| Files | Part |
| --- | --- |
| `<Image>.VXL`, `<Image>.HVA` | Body |
| `<Image>TUR.VXL`, `<Image>TUR.HVA` | Turret, only with `Turret=yes` |
| `<Image>BARL.VXL`, `<Image>BARL.HVA` | Barrel that moves up and down, optional, only with `Turret=yes` |

These are the settings for a tank that has all three:

```ini title="rules.ini"
[4TNK]                  ; Mammoth Tank, 4TNK.VXL, 4TNKTUR.VXL, 4TNKBARL.VXL
Turret=yes
```

```ini title="art.ini"
[4TNK]
Voxel=yes
PrimaryFireFLH=40,32,96 ; where its shots start
```

If one of the `.VXL` files has no `.HVA`, the whole unit is invisible.

An `.HVA` can move the parts of the body in several frames. The game plays them while the vehicle drives, and shows each one for 2 × [`WalkRate`](/keys/walkrate/) game frames. Use at most 32 frames, or the vehicle can be drawn facing the wrong direction.

## SHP vehicles

An SHP vehicle has a walking animation for each of its facings. Frames for standing and firing are optional:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the vehicle
Facings=                ; integer, 8, 16, 32 or 64, always set it
WalkFrames=12           ; integer, 1 to 127, for each facing
StandingFrames=         ; integer, 0 or 1, default is 1 with firing frames
FiringFrames=0          ; integer, 0 to 127, for each facing
```

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
WalkRate=1              ; integer, 1 or more, game frames per walking frame
```

The first facing points straight up on the screen, and the others follow clockwise.

With `StandingFrames=0`, the vehicle stands on the first walking frame.

### Frame order

An SHP vehicle has all walking frames first, then the standing frames, then the firing frames. In each of these blocks, all frames of the first facing are followed by all frames of the second, and so on. This vehicle has 12 walking frames, 1 standing frame and 4 firing frames for each of 8 facings:

```ini title="art.ini"
[SMECH]                 ; Wolverine
Facings=8
WalkFrames=12
StandingFrames=1
FiringFrames=4
```

| Frames | Content | Number |
| --- | --- | --- |
| 0 to 95 | Walking | 8 × 12 |
| 96 to 103 | Standing | 8 × 1 |
| 104 to 135 | Firing | 8 × 4 |
| 136 to 271 | Shadows of frames 0 to 135, in the same order | 136 |

The second half of the file always has to contain the shadows. Their color doesn't matter: everything that isn't transparent darkens the ground.

If your blocks are in another order, set where each one starts:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the vehicle
StartWalkFrame=0        ; integer, first walking frame, counted from 0
StartStandFrame=        ; integer, default is Facings × WalkFrames
StartFiringFrame=       ; integer, Facings × (WalkFrames + StandingFrames)
```

For example, the Wolverine would need `StartStandFrame=0` and `StartWalkFrame=8` if its standing frames came first. If you set one of these, the defaults of the others don't change.

The frames of a [wreck](/systems/destruction-and-debris/) are expected after the firing frames, and the default for their start assumes one standing frame for each facing. If your file is different, set [`StartDeathFrame`](/keys/startdeathframe/).

### SHP turrets

An SHP vehicle with a turret has the frames of the turret in the same file, one for each direction:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Turret=no               ; boolean, yes: has a turret
```

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the vehicle
TurretFacings=32        ; integer, 8, 16, 32 or 64
StartTurretFrame=-1     ; integer, first turret frame, -1 is 8 × WalkFrames
```

The order of the directions is the same as for the vehicle: up on the screen first, then clockwise. The turret is drawn over the center of the vehicle.

The default for `StartTurretFrame` fits a vehicle with 8 facings and no standing or firing frames. For others, put the turret frames after all other frames in the first half of the file, and set `StartTurretFrame` to the first of them.

A turret has no shadow, but its frames count for the shadow half of the file. This vehicle has 8 × 15 walking frames and 32 turret frames, so the shadows start at frame 152:

```ini title="art.ini"
[MMCH]                  ; Titan
Facings=8
WalkFrames=15           ; frames 0 to 119, the turret has 120 to 151
```

The barrel can be a voxel that moves up and down. It needs both `<Image>BARL.VXL` and `<Image>BARL.HVA`.

## Infantry

All animations of an infantry type are in one SHP. Its `Sequence` is a section that lists which frames belong to which animation:

```ini title="art.ini"
[E1]                    ; Light Infantry
Sequence=E1Sequence     ; string, name of a section, required

[E1Sequence]
Ready=0,1,1
Walk=8,6,6
Idle1=56,15,0,W
Idle2=71,14,0,E
Prone=86,1,6
Crawl=86,6,6
Die1=134,15,0
Die2=149,15,0
FireUp=164,6,6
FireProne=212,6,6
Down=260,2,2
Up=276,2,2              ; the last one, frames 276 to 291
```

Each line has three numbers, and some also have a direction:

1. The first frame of the animation, counted from `0`.
2. How many frames it has for one facing.
3. How many frames after the start of one facing the next one starts. This is usually the same as the second number. With `0`, the animation is the same for all facings.
4. Optional: the direction in which the infantry faces after the animation, for animations that turn it.

There are always 8 facings. The first one points straight up on the screen, and the others follow counterclockwise, unlike on vehicles.

The second half of the file contains the shadows in the same order, here frames 292 to 583.

All infantry needs at least `Ready`, `Walk`, `Die1` and `Die2`. Infantry with a weapon also needs `FireUp`. Infantry that lies down also needs `Down`, `Prone`, `Crawl`, `FireProne` and `Up`. Several infantry types can use the same sequence.

### Infantry firing

Infantry plays the `FireUp` animation of its `Sequence` when it fires while standing, and `FireProne` while lying down. Two settings with the same names choose the frame at which the shot is fired:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the infantry
FireUp=0                ; integer, frame of FireUp, 0 to number of frames
FireProne=0             ; integer, frame of FireProne, 0 to number of frames
```

The animation starts when the weapon has reloaded, and shows each frame for one game frame. So with a high value, the time between shots is longer than the weapon's [`ROF`](/keys/rof/#scope-weapontype). The same happens if the animation is much longer than the `ROF`, because the next one can't start before it has ended.

## Drawing order

A tall unit can be drawn over a bridge or cliff that should hide a part of it. The `ZFudge` settings move it back in the drawing order:

```ini title="rules.ini"
[SOMEUNIT]              ; vehicle, infantry or aircraft
ZFudgeBridge=0          ; integer, under a bridge
ZFudgeColumn=5          ; integer, behind the pillars of a road bridge
ZFudgeCliff=10          ; integer, behind a cliff
ZFudgeTunnel=10         ; integer, at the entrance of a tunnel
TooBigToFitUnderBridge=no ; boolean, only for vehicles with Turret=yes
```

Raise the value for the place where the unit is drawn over the terrain. Lower it if too much of the unit disappears there. If several of them apply, only the highest is used, so they aren't added up.

For a very tall vehicle, also set `TooBigToFitUnderBridge=yes`. While the vehicle is under a bridge or drives out of a war factory, its top is then drawn a little further to the front than the rest.

These settings only change how the unit is drawn, not where it can go.
