---
title: Harvesting
summary: "How harvesters find, collect and unload Tiberium, and how to set up refineries and silos."
category: buildings-economy
keys:
  - SpecialAnim
  - Dock
  - DockUnload
  - FillSilos
  - Harvester
  - HarvesterDumpRate
  - HarvesterImmune
  - HarvesterLoadRate
  - HarvesterUnit
  - Refinery
  - SiloDamage
  - Storage
  - TiberiumFarScan
  - TiberiumNearScan
  - UnloadingClass
  - UnloadingHarvester
related:
  - type: system
    id: tiberium
---

## Harvesters

These settings make a vehicle a harvester:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Harvester=no            ; boolean, yes: collects Tiberium
Storage=0               ; integer, units of Tiberium it can hold, at least 1
Dock=                   ; list of BuildingTypes, where it unloads

[General]
HarvesterUnit=          ; list of UnitTypes, all with Harvester=yes
```

A harvester only collects Tiberium while its owner has one of the buildings in `Dock`. The listed buildings also need [`DockUnload=yes`](/keys/dockunload/), or the harvester can't unload there.

Add every new harvester to `HarvesterUnit`. The AI doesn't count harvesters that aren't in this list, so it may build too many.

### Automatic harvesting

A harvester starts automatically when it leaves a war factory or comes with a refinery ([`FreeUnit`](/keys/freeunit/)). If the war factory has a rally point, the harvester drives there first and looks for Tiberium from there. If a player's harvester is already on the map at the start, it only starts automatically if its mission in the map file is `Harvest` or `Area Guard`.

After a move order, a player's harvester normally doesn't continue harvesting unless it stands on Tiberium. The [Guard hotkey](/commands/guardobject/) makes it harvest again.

Harvesters don't drive to Tiberium under a high bridge. A click there moves them onto the bridge.

### Finding Tiberium

A player's harvester drives to the nearest Tiberium that it can reach.

```ini title="rules.ini"
[AI]
TiberiumNearScan=6      ; float, cells, range after it has emptied a cell
TiberiumFarScan=32      ; float, cells, range of a new search
```

When its cell is empty, a harvester looks for the next one within `TiberiumNearScan`. If there is none, it returns to a refinery with what it has. When it is full, it remembers the nearest Tiberium in the same range and returns there after unloading, no matter how far away that is.

On its first trip, or if there is no Tiberium to return to, it searches within `TiberiumFarScan`. If it finds nothing, it stays where it is and searches again every few seconds, as long as its owner has a refinery.

In missions, a player's harvesters don't find Tiberium under the shroud. In skirmish and multiplayer, they do.

### Harvesting and unloading speed

Harvesters collect and unload Tiberium one unit at a time. All types of Tiberium take the same time.

```ini title="rules.ini"
[General]
HarvesterLoadRate=2     ; integer, at least 1, higher is slower
HarvesterDumpRate=.016  ; float, minutes at 15 fps, for each unit
```

Both settings apply to all harvesters.

Each unit lowers the [growth stage](/systems/tiberium/#growing-and-spreading) of the cell by one. A fully grown cell gives 11 units.

### Choosing a refinery

A refinery takes one harvester at a time, and is busy as soon as one is on its way to it. A harvester drives to the nearest free refinery that it can reach. If it is faster to wait at a busy one, it drives there, and checks again when it arrives.

Without an order from a player, a harvester only uses its owner's buildings that are in its [`Dock`](/keys/dock/) list. Players can also order it into their other free refineries, and into allied ones if the alliance is mutual. The owner of the harvester gets the Tiberium, not the owner of the refinery.

### Unloading artwork

While a harvester unloads, the game can draw it as another vehicle.

```ini title="rules.ini"
[AudioVisual]
UnloadingHarvester=     ; UnitType, for all Tiberium harvesters

[SOMEVEHICLE]           ; UnitType
UnloadingClass=         ; UnitType, for this vehicle instead of UnloadingHarvester
```

Only the look changes, but the game uses all artwork settings of the other vehicle, including its turret and whether it is a voxel model. So make that vehicle a copy of the harvester with a different image.

### Harvester truce

With a harvester truce, weapons and explosions don't damage harvesters, and vehicle thieves can't steal them. A mission has one if its map file sets `HarvesterImmune=yes`:

```ini title="map file"
[SpecialFlags]
HarvesterImmune=no      ; boolean, protects all vehicles in HarvesterUnit
```

In multiplayer, it is a game option that players set before the match. Skirmish has no truce.

## Refineries

These settings make a building a refinery:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
DockUnload=no           ; boolean, yes lets harvesters unload here
Storage=0               ; integer, units of Tiberium it can hold
Refinery=no             ; boolean, plays ProductionAnim after unloading
```

`Refinery=yes` alone doesn't let harvesters unload, and it doesn't give the building any storage. Without `Storage` on the refinery or another building, a player loses everything that the harvesters unload.

Low power doesn't stop harvesters from unloading, but they can't enter a building that is switched off.

The building plays its [`PreProductionAnim`](/keys/preproductionanim/) when a harvester begins to unload. With `Refinery=yes`, it plays its [`ProductionAnim`](/keys/productionanim/) when the harvester is empty, and the harvester waits until this animation is over. So don't use one that loops forever.

Add a new refinery to [`BuildRefinery`](/keys/buildrefinery/), or the AI doesn't treat it as one when it plans its base and replaces harvesters.

### Dock cell

Harvesters always unload in the third cell of the second row, counted from the top left cell of the foundation. If the foundation is only two cells wide, this cell is directly beside the building. With `Foundation=4x3`, it is the cell marked `D`:

```text
. . . .
. . D .
. . . .
```

The top left cell in this picture is the top corner of the building on the screen. The harvester turns to the right in the picture, which is east on the map. The cell can't be moved, so make the artwork fit it.

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Bib=no                  ; boolean, yes if 3 or more cells wide, except 3x3Refinery
```

```ini title="art.ini"
[SOMEBUILDING]
Foundation=1x1          ; width x height in cells, set at least 2x2
```

With only one row or column, the refinery doesn't play its unloading animations.

If the foundation is two cells wide, the dock cell is directly beside the building, and harvesters can drive there anyway. In a wider one, they need `Bib=yes`, except with `Foundation=3x3Refinery`, which leaves the dock cell free. If it is wider than three cells, the building also needs `Refinery=yes`.

## Silos

Any building can store Tiberium.

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Storage=0               ; integer, units of Tiberium it can hold
```

```ini title="art.ini"
[SOMEBUILDING]
SiloDamage=no           ; boolean, SpecialAnim shows how full it is
SpecialAnim=            ; AnimType, required for SiloDamage=yes

[SOMEANIM]              ; the animation in SpecialAnim
Rate=900                ; integer, set it to 0 for SiloDamage=yes
```

When a player's storage is full, all further Tiberium that their harvesters unload is lost. The harvesters don't wait until there is room.

### Stored Tiberium

Players spend their cash first, then their stored Tiberium. Each unit is worth the [`Value`](/keys/value/) of its type.

A player's buildings are filled in the order in which they were built, and emptied in the same order. What happens to the Tiberium in a building depends on how the player loses it:

- **Captured:** the new owner gets the Tiberium.
- **Sold:** the Tiberium moves to the owner's other buildings with `Storage`. What doesn't fit there is lost.
- **Destroyed:** the owner loses the Tiberium. Each unit can spill onto the ground one to three cells away, where Tiberium [can grow](/systems/tiberium/#terrain).

In skirmish and multiplayer, the AI gets the credits as soon as a harvester unloads, so it needs no storage for that.

### Filled silos

In a map, players can start with stored Tiberium:

```ini title="map file"
[Basic]
FillSilos=no            ; boolean, adds Tiberium worth about as much as their credits
```

Only players that have a building with `Storage` at the start get the Tiberium. It doesn't cost them any credits.
