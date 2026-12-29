---
title: Terrain
summary: "Land types, bridges, ice and destroyable cliffs, and how to add trees, overlays, barrels and craters."
category: maps-scenarios
keys:
  - AmmoCrateDamage
  - AnimationProbability
  - AnimationRate
  - BarrelDebris
  - BarrelExplode
  - BarrelParticle
  - BridgeExplosions
  - BridgeRepairHut
  - BridgeStrength
  - Burn
  - CellAnim
  - CliffBackImpassability
  - CollapseChance
  - Crater
  - DemandLoad
  - DestroyableBridges
  - DrawFlat
  - Explodes
  - Fire
  - Foundation
  - Height
  - Icebreaker
  - IceBreakingWeight
  - IceBreakSounds
  - IceCrackingWeight
  - IceCrackSounds
  - IceGrowthEnabled
  - IceGrowthRate
  - IceSolidifyFrameTime
  - IsAnimated
  - IsAnimatedTiberium
  - IsARock
  - Land
  - NoUseTileLandType
  - Overrides
  - Scorch
  - SnowOccupationBits
  - TemperateOccupationBits
  - TreeStrength
  - WaterBound
  - Weight
  - Width
  - YDrawFudge
related:
  - type: enum
    id: LandType
  - type: system
    id: movement-and-terrain
  - type: system
    id: base-adjacency
  - type: system
    id: tiberium
  - type: system
    id: walls-and-gates
  - type: system
    id: lighting
  - type: system
    id: theaters
---

## Land types

Every cell of a map has a land type, such as `Clear` or `Water`. Each land type has a section that sets who can move there, how fast, and whether players can build:

```ini title="rules.ini"
[SOMELANDTYPE]          ; one of the names in the table below
Track=0%                ; float, 0% to 100%, one line for each SpeedType
Buildable=no            ; boolean, allows buildings
```

A [`SpeedType`](/reference/enums/speed-type/) that isn't set has `0%`, which makes this terrain impassable for its units. [Movement](/systems/movement-and-terrain/#where-a-unit-can-go) explains what else a unit needs to get there.

The land type normally comes from the tile, where it is part of the artwork. An [overlay](/systems/terrain/#overlays) can replace it. There are only these twelve, and you can't add more:

| Land type | What is special about it |
| --- | --- |
| `Clear` | The default for overlays. |
| `Road` | Vehicles on bridges use its percentages. No [pavement](/systems/base-adjacency/#pavement) can be placed on it. |
| `Rough` | No special rules. |
| `Water` | Units also need a [`MovementZone`](/reference/enums/movement-zone/) for water. [Ships sink](/systems/destruction-and-debris/#sinking-ships) here, and [explosions](/systems/warheads/#explosion-animations) can become splashes. |
| `Beach` | Units also need a [`MovementZone`](/reference/enums/movement-zone/) for beaches. |
| `Ice` | Can [crack and break](/systems/terrain/#ice). |
| `Rock` | [`CliffBackImpassability`](/keys/cliffbackimpassability/) can turn other ground into it. |
| `Railroad` | For the rails of [trains](/systems/movement-and-terrain/#trains). |
| `Tunnel` | For the entrances of tunnels. |
| `Tiberium` | Only from overlays. Harvesters only collect here. |
| `Weeds` | Only from overlays. Weeders only collect here. |
| `Wall` | Only from overlays. It doesn't make them walls: that is [`Wall=yes`](/keys/wall/#scope-overlaytype). |

## Bridges

There are two types of bridges. Units can pass below a high bridge. A low bridge lies directly on the water or ground. It consists of overlays.

Explosions can destroy both if the warhead has [`Wall=yes`](/keys/wall/#scope-warheadtype):

```ini title="rules.ini"
[CombatDamage]
BridgeStrength=1000     ; integer, higher makes bridges stronger

[AudioVisual]
BridgeExplosions=       ; list of AnimTypes, when a high bridge collapses
```

```ini title="map file"
[SpecialFlags]
DestroyableBridges=yes  ; boolean, only in campaign missions
```

Damage to a bridge doesn't add up. Instead, each explosion on it has a chance to work, which is about its damage divided by `BridgeStrength`. An explosion with 1 damage never works, except with the [`IonCannonWarhead`](/keys/ioncannonwarhead/), which always does. A low bridge breaks at the first explosion that works. A high bridge usually needs two on the same section: the first one only damages it.

The explosion has to be on the bridge itself, between its two ends. Explosions on the ground below a high bridge don't damage it.

When part of a high bridge falls, units on and below it are destroyed. On a low bridge, only units that can't enter the terrain below are destroyed, such as tanks above water.

In skirmish and multiplayer, a match option determines whether bridges can be destroyed. [`BridgeDestruction`](/keys/bridgedestruction/) sets its initial value.

Missions can react to a destroyed bridge with the event [Bridge destroyed](/mapping/events/tevent-bridge-destroyed/).

### Bridge repair

An engineer that enters a bridge repair hut rebuilds the bridge next to it:

```ini title="rules.ini"
[SOMEHUT]               ; BuildingType
BridgeRepairHut=no      ; boolean
Immune=no               ; boolean, yes: the hut can't be destroyed
```

Place the hut directly beside the end of the bridge. If the hut is 2 cells away from the end of a high bridge, players can send an engineer into it, but the engineer can be lost without repairing the bridge.

Only a bridge with a gap can be repaired. This also fixes parts that are only damaged.

If the hut is destroyed, nobody can repair the bridge from there anymore. [Capture](/systems/capture/#bridge-repair) has more about the engineer.

## Ice

Heavy vehicles and explosions break ice, and vehicles on it can sink:

```ini title="rules.ini"
[General]
IceCrackingWeight=2     ; float, less than IceBreakingWeight
IceBreakingWeight=4     ; float

[SOMEVEHICLE]           ; UnitType
Weight=1                ; float
Icebreaker=no           ; boolean, breaks ice regardless of its Weight

[SOMEWARHEAD]           ; WarheadType
Fire=no                 ; boolean, damages ice, as does Wall=yes
```

This only works in theaters with [`IsIceGrowthEnabled=yes`](/keys/isicegrowthenabled/), by default only in snow, and on the tiles of the three [ice tile sets](/keys/ice1set/). In other theaters, ice is like any other ground.

What a vehicle does to the ice that it drives onto depends on its `Weight`:

| `Weight` | Result |
| --- | --- |
| Below `IceCrackingWeight` | The ice isn't damaged. |
| From `IceCrackingWeight` to below `IceBreakingWeight` | The ice cracks. If it is already cracked, it breaks. |
| `IceBreakingWeight` or more | The ice breaks immediately. |

Infantry doesn't damage ice, and ships only do with `Icebreaker=yes`.

Every explosion of a warhead with `Fire=yes` or [`Wall=yes`](/keys/wall/#scope-warheadtype) also cracks the ice in its cell, or breaks it if it is already cracked. The amount of damage has no effect, but it has to be above `0`.

Broken ice becomes water. A vehicle breaks 2x2 cells: its own and those in front of it. This doesn't work if one of them is land, so ice next to the shore often withstands even heavy vehicles.

Vehicles on broken ice sink, except those that can swim: the ones with an amphibious [`MovementZone`](/reference/enums/movement-zone/), `Water` or `WaterBeach`. Infantry is always lost. A vehicle that sinks needs the animation [`Wake`](/keys/wake/), or the game can crash.

### Ice growth

Cracked ice freezes again after a while, and ice can grow across the water:

```ini title="rules.ini"
[AudioVisual]
IceSolidifyFrameTime=500 ; integer, frames until a crack is gone
IceGrowthRate=1         ; float, minutes at 15 fps between two steps, 0 is off
```

```ini title="map file"
[Basic]
IceGrowthEnabled=yes    ; boolean, no: cracks don't freeze again either
```

The theater also needs [`IsIceGrowthEnabled=yes`](/keys/isicegrowthenabled/), which only snow has by default.

With each step, ice grows by up to one cell from its edges. This only happens in cells where the map allows it, with the [ice growth flag](/formats/scenario-terrain/) in `[IsoMapPack5]`. Open water never freezes by itself. The new edge pieces are random, and some of them don't grow any further.

In a mission, the trigger action [Ice growth](/mapping/actions/taction-ice-growth/) turns ice growth and the freezing of cracks on and off, like `IceGrowthEnabled`.

### Ice sounds

```ini title="rules.ini"
[AudioVisual]
IceCrackSounds=         ; list of VocTypes, one at random
IceBreakSounds=         ; list of VocTypes, default is IceCrackSounds
```

## Cliffs

Explosions can turn some cliffs into a slope that units can drive up:

```ini title="rules.ini"
[CombatDamage]
CollapseChance=100      ; integer, 0 to 100, percent for each explosion
```

Only two cliff tiles of each theater can collapse, those of its [`DestroyableCliffs`](/keys/destroyablecliffs/). Use one of them on the map where players should be able to open a way.

Any explosion that does damage in one of the cliff's cells can make the cliff collapse, regardless of the warhead. [Railguns](/keys/israilgun/) and [sonic waves](/keys/issonic/) can do it too. Players can normally attack these cliffs without holding Ctrl.

Don't remove the [animations of the debris](/keys/destroyablecliffs/), or the game can crash.

### Ground next to cliffs

Units on low ground right behind a cliff are hard to see. You can close this ground to them:

```ini title="rules.ini"
[General]
CliffBackImpassability=0 ; integer, 2: ground next to cliffs becomes Rock
```

## Terrain objects

Trees, rocks and similar things on a map are terrain objects. A new one needs an entry in the list and a section:

```ini title="rules.ini"
[TerrainTypes]
; after the original entries
200=SOMETREE

[SOMETREE]              ; TerrainType
Strength=               ; integer, default is TreeStrength
Immune=no               ; boolean, yes: can't be destroyed
YDrawFudge=0            ; integer, pixels, moves the picture down

[General]
TreeStrength=25         ; integer, for terrain objects without Strength
```

It also needs an SHP file in a [cached archive](/formats/mix/#caching), such as `SOMETREE.SHP`, with four frames in the theater palette: normal, almost destroyed, and the shadows of both. For different artwork in each theater, set [`Theater=yes`](/systems/unit-artwork/#theaters) in `art.ini`.

In a map, terrain objects are in the section `[Terrain]`. `30045=SOMETREE` is a tree in the cell with X `45` and Y `30`: the number is Y × 1000 + X with [`NewINIFormat=4`](/keys/newiniformat/).

Only warheads with [`Wood=yes`](/keys/wood/) damage terrain objects. Players have to hold Ctrl to attack them, unless the terrain object has [`LegalTarget=yes`](/keys/legaltarget/), or [`TreeTargeting`](/keys/treetargeting/) allows it for all of them. [Fire](/systems/destruction-and-debris/#burning-trees) can also spread between them.

Only animate terrain objects that are [Tiberium trees](/systems/tiberium/#tiberium-trees).

### Blocked cells

A terrain object blocks its cells for vehicles and buildings. Infantry with `MovementZone=Infantry` or `InfantryDestroyer` can walk past if you leave some room:

```ini title="rules.ini"
[SOMETREE]              ; TerrainType
TemperateOccupationBits=7 ; integer, 0 to 7, for theaters like temperate
SnowOccupationBits=7    ; integer, 0 to 7, for theaters with IsArctic=yes
```

```ini title="art.ini"
[SOMETREE]
Foundation=1x1          ; 1x1, 2x1, 1x2, 2x2, 2x3, 3x2 or 3x3, in cells
```

Each cell has three places for infantry. Add up the numbers of those that the object blocks:

| Number | Place in the cell, as seen on the screen |
| --- | --- |
| `1` | Right |
| `2` | Left |
| `4` | Bottom |

With `7`, the object blocks the whole cell. With `4`, infantry can use the places on the right and left. Use `7` for objects with more than one cell, because the numbers only work in the top one.

## Overlays

Overlays are things that lie in a cell, such as walls, Tiberium, crates, tracks, bridges and small rocks. A cell can only have one. A new overlay needs an entry at the end of the list and a section:

```ini title="rules.ini"
[OverlayTypes]
; after the original entries
250=SOMEOVERLAY

[SOMEOVERLAY]           ; OverlayType
Land=Clear              ; LandType, for its cell
NoUseTileLandType=yes   ; boolean, no: the cell has the land type of its tile
Overrides=no            ; boolean, yes: no crate or the like can replace it
```

```ini title="art.ini"
[SOMEOVERLAY]
DemandLoad=no           ; boolean, yes: loose file or any archive works
```

Always add it at the end: maps store overlays by their position in the list, and the game recognizes many original ones by it. Maps can only contain the first 255.

The overlay also needs an SHP file, unless it only consists of an [animation](/systems/terrain/#animated-overlays). The first half of its frames are the pictures in the theater palette, the second half their shadows. [Walls](/systems/walls-and-gates/#new-walls) and [Tiberium](/systems/tiberium/) have their own rules.

`Land` determines who can enter the cell. Use `Land=Rock` for an obstacle. With the default `Clear`, even water below the overlay counts as clear ground. For decoration that shouldn't change anything, set `NoUseTileLandType=no`.

You can't build on an overlay unless it has [`BuildableOver=yes`](/keys/buildableover/). Walls always block buildings. On steep slopes, only the map itself can place overlays.

### Drawing order

By default, an overlay is drawn flat on the ground, below units. For a rock or another thing that stands upright, change this:

```ini title="rules.ini"
[SOMEOVERLAY]           ; OverlayType
DrawFlat=yes            ; boolean, no: can hide units behind it
IsARock=no              ; boolean, yes: doesn't hide units on slopes beside it
```

### Animated overlays

An overlay can start an animation when it appears in a cell, such as the glow of a crystal:

```ini title="rules.ini"
[SOMEOVERLAY]           ; OverlayType
CellAnim=               ; AnimType
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType
IsAnimatedTiberium=no   ; boolean, yes: disappears with the overlay
```

Enter a new animation in `[Animations]` too. Set `IsAnimatedTiberium=yes` on one that loops forever, or it stays when the overlay is gone. It works for all overlays that can have a `CellAnim`, not only for Tiberium.

In a cell with Tiberium, the animation has the color of the Tiberium.

## Barrels

A barrel is an overlay that explodes when it is hit:

```ini title="rules.ini"
[SOMEBARREL]            ; OverlayType
Explodes=no             ; boolean

[CombatDamage]
AmmoCrateDamage=100     ; integer, damage with the C4Warhead

[AudioVisual]
BarrelExplode=          ; AnimType, required, the explosion
BarrelParticle=         ; ParticleSystem, required, in 1 of 4 explosions
BarrelDebris=           ; list of VoxelAnims, at most one is thrown
```

Every explosion with damage in its cell sets the barrel off, regardless of the warhead. The explosion of the barrel then does `AmmoCrateDamage` to everything nearby, with the [`C4Warhead`](/keys/c4warhead/). To attack a barrel, players have to hold Ctrl.

Barrels in the four cells that share an edge with its cell catch fire and explode a moment later. The fire is the animation `FIRE3`. Don't remove it from `[Animations]`, and give it a [`Damage`](/keys/damage/#scope-animtype) value in `art.ini`, or the other barrels don't explode. It does its damage with [`FlameDamage2`](/keys/flamedamage2/), so set this warhead too.

Destroyed buildings with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) also set barrels beside their top cell on fire.

## Smudges

Smudges are the craters and scorch marks that explosions leave on the ground. They have no effect on units or buildings. To add one:

```ini title="rules.ini"
[SmudgeTypes]
; after the original entries
100=SOMECRATER

[SOMECRATER]            ; SmudgeType
Crater=no               ; boolean, yes: can appear as a crater
Burn=no                 ; boolean, yes: can appear as a scorch mark
Width=1                 ; integer, cells, down to the right, 0: invisible
Height=1                ; integer, cells, down to the left, at least 1
```

It needs an SHP file in a [cached archive](/formats/mix/#caching), with a single frame in the theater palette and no shadow. If the smudge covers several cells, the frame shows all of them. [`Theater=yes`](/systems/unit-artwork/#theaters) works here too.

The game picks one at random from all smudges with `Crater=yes` or `Burn=yes` that fit. All cells have to be flat and free of overlays, buildings and other smudges, and their tiles need [`Morphable=yes`](/keys/morphable/).

Smudges come from [animations](/systems/terrain/#craters-from-animations) and destroyed buildings.

A map can also have smudges from the start, in the section `[Smudge]`: `0=SOMECRATER,45,30,0` is one in the cell with X `45` and Y `30`. The last value is always `0`. These also appear where the ground doesn't fit.

### Craters from animations

An animation, such as the explosion of a weapon, can leave a crater or a scorch mark:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Crater=no               ; boolean, leaves a crater
Scorch=no               ; boolean, leaves a scorch mark and a small fire
```

With both, one of the two appears at random. The animation has to play less than 30 leptons above the ground.

Animations mostly leave smudges of a single cell, if there are any that fit. Animations whose [largest frame](/keys/scorch/) is both wider than 48 and higher than 40 pixels also use larger smudges.

These craters are only pictures. To lower the ground, use [`Deform`](/systems/warheads/#craters) on the warhead.
