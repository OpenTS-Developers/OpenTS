---
title: Building placement
summary: "Where players can place buildings, which ground and how much space a building needs, and how to make upgrades."
category: buildings-economy
keys:
  - Adjacent
  - BaseNormal
  - Buildable
  - BuildableOver
  - BuildingSlam
  - BuildOffAllyAnyStructure
  - Foundation
  - PlaceAnywhere
  - PowersUpBuilding
  - PowersUpToLevel
  - Upgrades
  - WaterBound
related:
  - type: format
    id: spawn-ini
---

A player can place a finished building where all of this is true:

- It is in the player's [build area](/systems/base-adjacency/#build-area).
- Every cell of its [foundation](/systems/base-adjacency/#foundation) is free, and the [ground](/systems/base-adjacency/#ground) allows buildings.
- No part of the building is under the shroud.

[Upgrades](/systems/base-adjacency/#upgrades) are placed on another building instead of on the ground, and [pavement](/systems/base-adjacency/#pavement) has different rules.

To add a building that players can place, give it at least a `Strength`, besides the settings for its [production](/systems/production/):

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType, listed in [BuildingTypes]
Strength=0              ; integer, health, required, at least RepairStep

[AudioVisual]
BuildingSlam=           ; VocType, when the player places a building
```

## Build area

Players can only place a building close to one that they already own. This is called adjacency:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType that is placed
Adjacent=3              ; integer, cells, how many may be free in between

[SOMEOTHERBUILDING]     ; BuildingType that already stands there
BaseNormal=yes          ; boolean, others can be placed near it
```

With a higher `Adjacent` on a power plant, the power plant itself can be farther away from the base, but other buildings can't be farther away from the power plant. The distance is measured between the foundations, including diagonally.

Walls can also be placed near the player's own [walls](/systems/walls-and-gates/).

The build area only limits what players place from the sidebar, except upgrades. The [AI](/systems/ai-base-building/), vehicles that deploy, and the action [Create Building At](/mapping/actions/taction-create-building-at/) ignore it.

## Building next to allies

In skirmish and multiplayer, a match can allow players to build next to the buildings of their allies too. The rules can limit this to Construction Yards:

```ini title="rules.ini"
[MultiplayerDefaults]
BuildOffAllyAnyStructure=yes ; boolean, no is only next to Construction Yards
```

This needs `BuildOffAlly=yes` in the [client launch file](/formats/spawn-ini/) or the [launch request](/formats/launch-request/), where the default is `no`. The menus of the game have no option for it.

Both players have to be allied with each other, and the building of the ally needs [`BaseNormal=yes`](/keys/basenormal/). Walls can't be continued from the walls of an ally.

## Foundation

The foundation is the block of cells that a building stands on:

```ini title="art.ini"
[SOMEIMAGE]             ; Image of the building, or its name if it has none
Foundation=1x1          ; BSizeType, size in cells, such as 2x3
```

Choose the size that fits the picture. Units can drive through the parts of the picture that are outside of the foundation. A bib isn't part of it.

Only the sizes in the [list of foundations](/reference/enums/building-foundation/) work. The first number is the length of the side that goes down to the right on the screen, and the second is the length of the side that goes down to the left.

## Ground

Every cell of the foundation has to be free, and its land type has to allow buildings:

```ini title="rules.ini"
[SOMELANDTYPE]          ; such as [Clear] or [Rough]
Buildable=no            ; boolean

[SOMEOVERLAY]           ; OverlayType
BuildableOver=no        ; boolean, this overlay doesn't block buildings

[SOMEBUILDING]          ; BuildingType
WaterBound=no           ; boolean, is placed on water instead of land
PlaceAnywhere=no        ; boolean, ignores everything in this section
```

A cell is blocked by:

- units, buildings, trees and other terrain objects
- overlays without `BuildableOver=yes`, such as Tiberium, crates and walls
- slopes, bridges, even destroyed ones, and the space below them

With `WaterBound=yes`, every cell needs a land type with a `Float` above `0`, such as `[Water]`, instead of `Buildable=yes`. Slopes and bridges don't block these buildings.

Some buildings, such as [gates](/systems/walls-and-gates/), can be placed on the player's own walls or laser fences.

## Pavement

A building can change the ground into another tile, such as pavement. The building itself then disappears:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
ToTile=                 ; string, name of a tile, such as pvclr01
```

The name is the `FileName` of the tile set in the [theater control file](/formats/theater-control/) and the number of the tile in this set, with two digits.

Only cells where a building could be placed get the new tile, but units and trees don't matter here. Roads and tiles with [`Morphable=no`](/keys/morphable/) aren't changed. The pavement can be placed if at least one cell gets a new tile.

Pavement has to be in the [build area](/systems/base-adjacency/#build-area), but it can be placed under the shroud and reveals the cells around it.

## Upgrades

An upgrade is a building that players place on another one of their buildings, and that becomes a part of it:

```ini title="rules.ini"
[SOMEUPGRADE]           ; BuildingType
PowersUpBuilding=       ; BuildingType that it can be placed on, up to 23 characters
PowersUpToLevel=-1      ; integer, set it to 1, 2 or 3 only for a wall tower

[SOMEBUILDING]          ; BuildingType that gets the upgrades
Upgrades=0              ; integer, how many fit, set it to 1, 2 or 3
```

It can't be placed on the buildings of allies. Placing an upgrade also repairs the building completely.

When a player captures the building, its upgrades work for them too. The AI normally sells them in skirmish and multiplayer games.

When the player clicks the building with the sell cursor, its last upgrade is sold first. If the building can't be sold, its upgrades can't be sold either.

### Upgrade effects

These settings of an upgrade have an effect on the building that it is placed on:

- `Power`: the amount of power the upgrade [produces or uses](/systems/power/) is added to the amount the building produces or uses.
- `SuperWeapon` and `SuperWeapon2`: the player gets the superweapon.
- `Primary` and `Secondary`: they replace the weapons of the building. If several upgrades have one of them, the one that was placed first is used.

Others, such as `Sight`, `Radar` or `Strength`, have no effect.

If the building or one of its upgrades has a weapon, give all of its upgrades one. So that the building can fire, the upgrade needs a `Primary`, and either the same weapon as `Secondary` or a [`Burst`](/keys/burst/) above `1` on one of the two. The building then fires both weapons at a target that they can hit.

### Upgrade setup

The power turbine is an upgrade for the GDI power plant:

```ini title="rules.ini"
[GAPOWR]                ; GDI Power Plant
Upgrades=2

[GAPOWRUP]              ; Power Turbine, the rest as for other buildings
PowersUpBuilding=GAPOWR
Prerequisite=GAPOWR
Power=50
Image=GAPOWR_B          ; animation, at most 15 characters
```

```ini title="art.ini"
[GAPOWR]
PowerUp1LocXX=-24       ; pixels, position of the first upgrade
PowerUp1LocYY=13
PowerUp1LocZZ=-17       ; depth, to draw it in front of the building
PowerUp1YSort=-5        ; also depth, usually -5

[GAPOWR_B]              ; the Image of the upgrade
Cameo=TURBICON
```

List the upgrade in `[BuildingTypes]`. Its `Image`, or its name if it has none, has to be in `[Animations]`, or you can't see the upgrade on the building. For the second and third upgrades, the names of the position settings start with `PowerUp2` and `PowerUp3`.

Set the building as the `Prerequisite` of the upgrade, or players can build the upgrade without having the building. They can still build one when all of their buildings are full, and then have to cancel it before they can build another building.

### Wall tower upgrades

The building in [`WallTower`](/keys/walltower/) gets its weapon and its turret from an upgrade:

```ini title="rules.ini"
[SOMEUPGRADE]           ; BuildingType
PowersUpBuilding=       ; BuildingType, the one in WallTower
PowersUpToLevel=-1      ; integer, set it to 1, 2 or 3 to choose the turret
Turret=no               ; boolean, yes: has a turret
Primary=                ; WeaponType, required to fire
Secondary=              ; WeaponType, the same, or use one with a Burst above 1
```

`PowersUpToLevel` selects the animation for the turret: the `Image` of the tower followed by `_B` for `1`, `_C` for `2` and `_D` for `3`, such as `GACTWR_B`. List these animations in `[Animations]`.

The tower only has space for one of these upgrades and doesn't need `Upgrades`.
