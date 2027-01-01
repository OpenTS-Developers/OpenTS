---
title: Tiberium
summary: "How to set up Tiberium types and trees, and how Tiberium grows, poisons infantry, heals units and explodes."
category: buildings-economy
keys:
  - AllowTiberium
  - AltImage
  - AnimationProbability
  - AnimationRate
  - Buildable
  - ChainReaction
  - Color
  - DamageToInfantry
  - Debris
  - Growth
  - GrowthPercentage
  - Image
  - IsAnimated
  - LargeVisceroid
  - Power
  - SmallVisceroid
  - SpawnsTiberium
  - Spread
  - SpreadPercentage
  - Tiberium
  - TiberiumChainReaction
  - TiberiumDeathToVisceroid
  - TiberiumExplosionDamage
  - TiberiumExplosive
  - TiberiumGrows
  - TiberiumGrowthEnabled
  - TiberiumHeal
  - TiberiumProof
  - TiberiumSpreads
  - TiberiumToSpawn
  - Value
related:
  - type: system
    id: produce-cash
  - type: action
    id: TACTION_TIB_GROWTH
  - type: enum
    id: LandType
---

## Tiberium types

Each type of Tiberium has its own section, which sets what it is worth and how it looks:

```ini title="rules.ini"
[Tiberiums]
0=SOMETIBERIUM          ; list of all types, at most four

[SOMETIBERIUM]          ; Tiberium type
Image=                  ; integer, 1 to 4, artwork, each type needs its own
Value=0                 ; integer, credits for each harvested unit
Color=                  ; ColorScheme, default is the first in [Colors]
```

To make your own type, change the section of one that you don't need.

### Overlays

On the map, Tiberium consists of overlays, which have these settings:

```ini title="rules.ini"
[SOMEOVERLAY]           ; OverlayType
Tiberium=no             ; boolean
Land=Clear              ; LandType, Clear becomes Tiberium if Tiberium=yes
```

Each `Image` uses its own [set of overlays](/keys/image/#scope-tiberium).

Harvesters only collect from cells with the [land type](/reference/enums/land-type/) `Tiberium`.

## Growing and spreading

Each cell with Tiberium has a growth stage from `0` to `11`, and a harvester gets one unit for each stage. When a cell grows, it gains one stage. When it spreads, a cell next to it gets new Tiberium at stage `5`.

```ini title="rules.ini"
[SOMETIBERIUM]          ; Tiberium type
Growth=0                ; integer, frames between two rounds, 0 is fastest
GrowthPercentage=.1     ; float, share of the cells, see below, 0 is off
Spread=0                ; integer, frames between two rounds, 0 is fastest
SpreadPercentage=.1     ; float, share of the cells, see below, 0 is off
```

A round is for the whole map. In each one, a random number of the cells that can grow or spread do so. `GrowthPercentage` and `SpreadPercentage` set the highest possible number as a share of these cells, but it is always from 5 to 50 cells for growing and from 5 to 25 for spreading. So once a type covers a large part of the map, each of its cells grows more slowly.

A fully grown cell that is only partly harvested or damaged normally doesn't grow back. An empty cell can get new Tiberium from the cells around it.

### Terrain

Tiberium can only spread to a cell if all of this is true:

- Its land type has [`Buildable=yes`](/keys/buildable/).
- Its tile set has [`AllowTiberium=yes`](/keys/allowtiberium/), which you have to set for new tile sets.
- It is flat or a simple slope, with two neighboring corners raised. Tiberium with `Image=2` only spreads to flat cells.
- It has no overlay. This includes other Tiberium.
- It has no Tiberium tree and no building, except for invisible ones such as light posts.
- There is no bridge above it, not even a destroyed one.

New Tiberium from trees, crates and all other sources needs the same kind of cell.

## Growth on a map

A map can stop Tiberium from growing or spreading, or make it grow faster:

```ini title="map file"
[Basic]
TiberiumGrowthEnabled=yes ; boolean, no stops both growing and spreading

[SpecialFlags]
TiberiumGrows=no          ; boolean, grows faster, only used in missions
TiberiumSpreads=yes       ; boolean, only used in missions
```

`TiberiumGrowthEnabled` works in every type of game. In multiplayer, Tiberium grows about three times as fast as in skirmish.

None of these settings stops [Tiberium trees](/systems/tiberium/#tiberium-trees).

### Stages at the start

The growth stages in the map file have hardly any effect. At the start, the visible stage of each cell depends on how many of the eight cells around it have the same type of Tiberium: `11` if all of them do, `0` if none does.

## Tiberium trees

A Tiberium tree plants Tiberium on a cell next to it each time its animation has played:

```ini title="rules.ini"
[SOMETREE]              ; TerrainType
SpawnsTiberium=no       ; boolean
TiberiumToSpawn=0       ; integer, 0 to 3, position in [Tiberiums]
IsAnimated=no           ; boolean, yes: plays its animation
AnimationRate=0         ; integer, set it to 1 or more, game frames per frame
AnimationProbability=0  ; float, set it above 0, up to 1, chance per game frame
```

The new Tiberium has growth stage `5`. The tree picks a random cell where Tiberium [can spread](/systems/tiberium/#terrain).

Random maps only use the Tiberium trees `TIBTRE01` to `TIBTRE03`.

## Tiberium poisoning

Infantry takes damage with every step on Tiberium, but not while it stands still. Vehicles, aircraft and buildings are immune to it.

```ini title="rules.ini"
[SOMETIBERIUM]          ; Tiberium type
DamageToInfantry=-1     ; integer, damage per step, -1: Power / 10, at least 1
Power=0                 ; integer, also used for explosions

[SOMEINFANTRY]          ; InfantryType
TiberiumProof=no        ; boolean, yes makes it immune
```

The damage is the same for all infantry, regardless of its armor type and rank. It doesn't depend on how much Tiberium is in the cell either.

The [veteran ability](/systems/veterancy/#abilities) `TIBERIUM_PROOF` also makes infantry immune. Infantry that Tiberium kills normally turns into a [visceroid](/systems/tiberium/#visceroids).

## Tiberium healing

Units with `TiberiumHeal=yes` heal while they are on Tiberium or fly over it:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType, UnitType or AircraftType
TiberiumHeal=no         ; boolean

[General]
TiberiumHeal=.0167      ; float, minutes at 15 fps, how often, at least .0012
```

Vehicles and aircraft heal by [`RepairStep`](/keys/repairstep/) each time, and infantry by [`IRepairStep`](/keys/irepairstep/).

Infantry with `TiberiumHeal=yes` also needs [`TiberiumProof=yes`](/keys/tiberiumproof/), or walking on Tiberium still damages it.

The [veteran ability](/systems/veterancy/#abilities) `TIBERIUM_HEAL` heals units in the same way.

Units only heal on Tiberium with the [land type](/keys/land/) `Tiberium`.

## Tiberium explosions

Tiberium can explode when a weapon hits it, when a vehicle that carries it is destroyed, and when certain animations appear on it. The explosions use the warhead in [`C4Warhead`](/keys/c4warhead/).

### Chain reactions

A weapon can make the Tiberium that it hits explode, and this can set off the Tiberium around it:

```ini title="rules.ini"
[SOMEOVERLAY]           ; OverlayType, with Tiberium=yes
ChainReaction=no        ; boolean, yes lets it explode

[SOMEWARHEAD]           ; WarheadType
Tiberium=no             ; boolean, yes sets off Tiberium

[SOMETIBERIUM]          ; Tiberium type
Power=0                 ; integer
```

Normally only the cell at the center of the weapon's explosion can explode, or normally all cells in the radius if the warhead has a [`CellSpread`](/systems/warheads/#explosion-radius). The chance is 5% for each growth stage of the Tiberium, which goes up to 11. Below stage 2, it can't explode.

The damage depends on the growth stage:

```text
removed stages = growth stage / 2, rounded down
damage         = removed stages × Power
```

Each surrounding cell with Tiberium at stage 3 or higher has an 80% chance of being hit 15 to 120 frames later. If hit, it has a 5% chance of exploding for each growth stage. This only works if [`C4Warhead`](/keys/c4warhead/) has `Tiberium=yes` too.

### Harvester explosions

Vehicles can explode with the Tiberium that they carry when they are destroyed:

```ini title="rules.ini"
[CombatDamage]
TiberiumExplosive=no    ; boolean, for all vehicles

[SOMETIBERIUM]          ; Tiberium type
Power=0                 ; integer, damage for each unit of Tiberium

[SOMEVEHICLE]           ; UnitType
Explosion=              ; list of AnimTypes, required
```

The explosion affects an area of about 5x5 cells, or the [`CellSpread`](/systems/warheads/#explosion-radius) of the warhead in `C4Warhead`. In a match or mission with a [harvester truce](/systems/harvesting/#harvester-truce), these explosions are turned off.

Vehicles with [`Explodes=yes`](/keys/explodes/) or the [ability](/systems/veterancy/#abilities) `EXPLODES` also leave the types of Tiberium that they carried in up to 9 cells, even without `TiberiumExplosive=yes`. A strong explosion can deform the ground, and no Tiberium appears on slopes that are too steep for it.

### Explosion animations

An animation, such as one in the [`AnimList`](/keys/animlist/) of a warhead, can make all the Tiberium in its cell explode:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
TiberiumChainReaction=no ; boolean
```

```ini title="rules.ini"
[CombatDamage]
TiberiumExplosionDamage=100 ; integer, for all of these animations

[SOMETIBERIUM]          ; Tiberium type
Debris=                 ; list of AnimTypes, one of them can appear
```

This works on all Tiberium, even if its overlay doesn't have [`ChainReaction=yes`](/keys/chainreaction/). The explosion doesn't set off the cells around it.

## Visceroids

Infantry that is killed by Tiberium normally turns into a small visceroid, and so do infantry and anything with [`Crewed=yes`](/keys/crewed/) that is killed by [gas](/systems/particle-systems/#gas). The visceroid belongs to `Neutral`. If two small visceroids are next to each other, they normally merge into a large one.

```ini title="rules.ini"
[General]
SmallVisceroid=         ; UnitType, required
LargeVisceroid=         ; UnitType

[SOMESMALLVISCEROID]    ; UnitType, the one in SmallVisceroid
SmallVisceroid=no       ; boolean, yes: behaves like a small visceroid

[SOMELARGEVISCEROID]    ; UnitType, the one in LargeVisceroid
LargeVisceroid=no       ; boolean, yes: behaves like a large visceroid
```

```ini title="map file"
[Basic]
TiberiumDeathToVisceroid=yes ; boolean, no: nothing turns into visceroids
```

The settings in `[General]` only choose the vehicles. Without `yes` in its own section, a vehicle doesn't wander around, merge or look for Tiberium.

Visceroids wander around when they have no orders, even if they belong to a player. When their health is below [`ConditionYellow`](/keys/conditionyellow/), they look for Tiberium within 15 cells. To heal there, they also need [`TiberiumHeal=yes`](/keys/tiberiumheal/).

### Visceroid artwork

A visceroid is an SHP vehicle with a second SHP for its attack:

```ini title="rules.ini"
[SOMEVISCEROID]         ; UnitType, with SmallVisceroid or LargeVisceroid
Image=                  ; filename, without extension, 90 frames
AltImage=               ; filename, without extension, 40 frames
```

Frames 0 to 29, 30 to 59 and 60 to 89 are three animations, which play in random order while the visceroid moves or stands still. They are the same for all directions. The attack has five frames for each of eight directions.

Visceroids have no shadow, so neither file needs shadow frames.
