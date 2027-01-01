---
title: Veins
summary: "How to place veinhole monsters, how their veins grow and hurt units, and how to harvest the veins."
category: buildings-economy
keys:
  - Dock
  - DockUnload
  - HarvesterDumpRate
  - HarvesterLoadRate
  - ImmuneToVeins
  - IsVeinhole
  - IsVeinholeMonster
  - IsVeins
  - MaxVeinholeGrowth
  - Storage
  - TiberiumFarScan
  - TiberiumNearScan
  - VeinAttack
  - VeinDamage
  - VeinGrowthEnabled
  - VeinGrowthRate
  - Veinhole
  - VeinholeGrowthRate
  - VeinholeMonsters
  - VeinholeMonsterStrength
  - VeinholeShrinkRate
  - VeinholeTypeClass
  - VeinholeWarhead
  - WeedCapacity
  - Weeder
related:
  - type: action
    id: TACTION_VEIN_GROWTH
  - type: enum
    id: LandType
  - type: system
    id: tiberium
---

## Veinhole monsters

A veinhole monster sits in one cell of the map and grows veins around it. It has no owner and doesn't move. All monsters on a map use the same TerrainType:

```ini title="rules.ini"
[General]
VeinholeTypeClass=      ; TerrainType, the section below, required

[SOMEMONSTER]           ; TerrainType
Strength=               ; integer, default is TreeStrength
Armor=wood              ; ArmorType
IsVeinhole=no           ; boolean, yes: players can click on the monster
```

The `Image` of the TerrainType has no effect. The artwork is always `VEINHOLE` with the [extension of the theater](/systems/theaters/#files), such as `VEINHOLE.TEM`.

### Overlays

On the map, the monster and its veins are overlays:

| Overlay | Position in `[OverlayTypes]` | Where it is |
| --- | --- | --- |
| `VEINS` | 126 | Cells with veins |
| `VEINHOLE` | 167 | The cell of the monster |
| `VEINHOLEDUMMY` | 178 | The eight cells around the monster |

The game recognizes them by their position in the list, counted from `0`, and not by their name or the number in front of the `=`. So add new overlays at the end. These settings make the three work:

```ini title="rules.ini"
[VEINHOLE]              ; OverlayType
IsVeinholeMonster=no    ; boolean, yes: explosions can damage the monster
IsVeins=no              ; boolean, set it to yes
Land=Clear              ; LandType, set it to Rock, or veins can grow over it

[VEINHOLEDUMMY]         ; OverlayType
IsVeins=no              ; boolean, set it to yes

[VEINS]                 ; OverlayType
IsVeins=no              ; boolean, set it to yes
Land=Clear              ; LandType, set it to Weeds for vein harvesters
```

### Placement

To put a monster on a map, place the `VEINHOLE` overlay on flat ground. The game adds the `VEINHOLEDUMMY` overlays when the map starts.

**The monster also needs some veins to start with, or it doesn't grow any.** Place `VEINS` overlays with frame `48` or higher in a ring around the monster and the eight cells next to it. These are fully grown veins. The game chooses the right picture for each cell, and adds the thin veins around them.

At the start, the game removes thin veins that you have placed yourself, and all veins that aren't connected to a monster.

Placing a monster doesn't change the ground. If it should sit in a pit, lower its cell by one level and put slopes around it.

[Random maps](/systems/map-generation/) can have veinhole monsters too.

### Growth

The veins of a monster grow in steps of a few cells. Where vein harvesters have collected them, they can grow back. This counts toward the limit in `MaxVeinholeGrowth` again, so at some point the monster stops growing for the rest of the game.

```ini title="rules.ini"
[General]
VeinholeGrowthRate=100  ; integer, frames between two steps, 0 is fastest
MaxVeinholeGrowth=1000  ; integer, cells for each monster, well above 100
```

```ini title="map file"
[Basic]
VeinGrowthEnabled=yes   ; boolean
```

### Terrain

Veins normally only grow onto a cell if all of this is true:

- It is flat or a simple slope, with two neighboring corners raised. A flat cell next to other kinds of slopes doesn't work either.
- The land type of the cell and of the four cells next to it (not diagonally) isn't `Water`, `Beach`, `Ice` or `Rock`.
- These five cells have no overlay, except for overlays with [`IsVeins=yes`](/keys/isveins/#scope-overlaytype).

So you can stop veins with walls, Tiberium or water. Units, buildings and trees don't stop them: veins also grow under buildings and damage them.

### Attacking the monster

Players can attack a monster like an enemy building. Units don't attack it automatically, unless [its veins damage them](/systems/veins/#returning-fire).

Explosions only damage the monster if the `VEINHOLE` overlay has [`IsVeinholeMonster=yes`](/keys/isveinholemonster/). They have to hit its own cell, unless the warhead has a [`CellSpread`](/systems/warheads/#explosion-radius) that reaches it. Weapons with [`IsSonic=yes`](/keys/issonic/) or [`UseFireParticles=yes`](/keys/usefireparticles/) do no damage to it, and neither does gas.

A monster releases gas for about 120 frames after each hit that damages it but doesn't destroy it. The gas is the particle `GasCloudM1`, which always has this name, and drifts in a random direction. What it does depends on the settings of this particle and its [`NextParticle`](/systems/particle-systems/#next-particle).

### Destruction

When a monster is destroyed, veins first grow on all suitable cells up to 2 cells around it. Then the veins disappear step by step, starting with those that are farthest away. Until then, they still damage units and can be harvested.

```ini title="rules.ini"
[General]
VeinholeShrinkRate=100  ; integer, frames between two steps, 0 is fastest
```

## Vein damage

Fully grown veins damage all units and buildings in their cell, regardless of the owner. Thin veins and veins on slopes are harmless.

```ini title="rules.ini"
[General]
VeinDamage=2            ; integer, damage on every second frame

[CombatDamage]
VeinholeWarhead=        ; WarheadType, required

[AudioVisual]
VeinAttack=             ; AnimType, the animation below

[SOMETECHNO]            ; TechnoType
ImmuneToVeins=no        ; boolean, yes: takes no damage from veins
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType
IsVeins=no              ; boolean, yes: does the damage
LoopCount=0             ; integer, set it to -1, or the damage soon stops
```

Units in the air are safe, and hover units usually are too. Veterans and elites can become immune with the [ability](/systems/veterancy/#abilities) `VEIN_PROOF`.

EVA doesn't warn the player when veins damage a building.

Players can't place buildings on veins, unless `[VEINS]` has [`BuildableOver=yes`](/keys/buildableover/) and the land type `Weeds` has [`Buildable=yes`](/keys/buildable/).

### Returning fire

Units with a weapon can attack the monster automatically when its veins damage them:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType, the one in VeinholeWarhead
Veinhole=no             ; boolean, yes to attack the monster
```

The player's units only do this if they have no target and no move order. The monster also has to be in range of their weapon or within their [`Sight`](/keys/sight/) plus half a cell. The AI's units can do it from any distance, even if they have another order.

## Vein harvesting

Vein harvesters collect veins, which can [charge a chemical missile](/systems/superweapons/#charging-with-veins). Players get no credits for them.

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Weeder=no               ; boolean, yes: collects veins
Storage=0               ; integer, units of veins it can hold, an even number
Dock=                   ; list of BuildingTypes, where it unloads
ImmuneToVeins=no        ; boolean, set it to yes, or the veins damage it

[VEINS]                 ; OverlayType
Land=Clear              ; LandType, set it to Weeds, or it isn't harvested
```

Vein harvesters only collect from cells with the [land type](/systems/terrain/#land-types) `Weeds`, which comes from the `VEINS` overlay and not from the ground. Thin veins can't be harvested.

A cell with fully grown veins gives 2 units, and the harvester collects them in one go. If it has room for only 1 more, the other is lost. [`HarvesterLoadRate`](/keys/harvesterloadrate/) and [`HarvesterDumpRate`](/keys/harvesterdumprate/) determine how fast it harvests and unloads, as for Tiberium harvesters.

The harvester [looks for veins](/systems/harvesting/#finding-tiberium) and [starts automatically](/systems/harvesting/#automatic-harvesting) like a Tiberium harvester. If you place one on a map, give it the mission `Harvest` or `Area Guard`.

### Unloading

Vein harvesters unload at a building with `Weeder=yes`. They only drive to it by themselves if it is in their `Dock` list:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Weeder=no               ; boolean, yes: vein harvesters can unload here
Bib=no                  ; boolean, yes if the foundation is 3 or more cells wide
PipScale=none           ; Tiberium: pips show how full the storage is

[General]
WeedCapacity=0          ; integer, units of veins a player can store, above 0
```

The harvester unloads in the same [cell of the foundation](/systems/harvesting/#dock-cell) as at a refinery.

Each player has a single supply of stored veins, regardless of the number of buildings. So the veins aren't lost when a building is sold, captured or destroyed. While the storage is full, all further veins that the harvesters unload are lost.
