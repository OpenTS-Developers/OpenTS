---
title: Production
summary: "How to make units, buildings and factories available to players, and what determines their cost, build time and refund."
category: buildings-economy
keys:
  - AltToRally
  - BuildConst
  - BuildLimit
  - BuildSpeed
  - ConstructionYard
  - Cost
  - DoubleOwned
  - ExitCoord
  - Factory
  - FactoryCategories
  - FreeUnit
  - GameSpeedBias
  - GDIBarracks
  - MaximumQueuedObjects
  - MultiMCV
  - MultipleFactory
  - MultipleFactoryCap
  - NODBarracks
  - Owner
  - Prerequisite
  - PrerequisiteBarracks
  - PrerequisiteFactory
  - PrerequisiteGDIFactory
  - PrerequisiteNodFactory
  - PrerequisitePower
  - PrerequisiteRadar
  - PrerequisiteTech
  - ProductionCategory
  - RecheckPrerequisites
  - RefundPercent
  - SellSound
  - Soylent
  - TechLevel
  - Unsellable
  - WallBuildSpeedCoefficient
  - WeaponsFactory
related:
  - type: system
    id: ai-base-building
  - type: system
    id: power
---

## New units and buildings

To let players build a new unit or building, enter it in [the list for its type](/formats/rules-registries/#new-types) and set at least its tech level and its owners:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
TechLevel=255           ; integer, set it to 10 or less
Owner=                  ; list of countries
Prerequisite=           ; list of BuildingTypes or groups that the player needs
Cost=0                  ; integer, credits
```

It appears on the sidebar when the player has a [factory](/systems/production/#new-factories) for it, all of its [prerequisites](/systems/production/#prerequisites) and a high enough [tech level](/systems/production/#tech-level). It also needs an [owner](/systems/production/#owners) in common with the factory.

If it doesn't appear, check `TechLevel` and `Owner` first. There is no error message.

The AI follows [different rules](/systems/production/#ai).

## Tech level

Players can build everything with a `TechLevel` up to their own tech level, except with `-1`:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
TechLevel=255           ; integer, 0 for every tech level, -1 for never
```

The tech level of a player depends on the game:

| Game | Tech level of the player |
| --- | --- |
| Mission | [`TechLevel`](/keys/techlevel/#scope-house-per-scenario) of the player's house in the map file. Without it, `1` in the first mission of a campaign, `2` in the second and so on |
| Skirmish and multiplayer | Chosen before the game. [`TechLevel`](/keys/techlevel/#scope-global-rules) in `[MultiplayerDefaults]` is preselected |
| Skirmish and multiplayer, started by a client | `TechLevel` in the [launch file](/formats/spawn-ini/) |

## Prerequisites

Players need at least one of each building in `Prerequisite`. Allied buildings don't count:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Prerequisite=           ; list of BuildingTypes or groups, such as POWER

[General]
RecheckPrerequisites=no ; boolean, checks again when a building is lost
```

When a player loses a prerequisite, the cameo normally stays on the sidebar. With `RecheckPrerequisites=yes`, it disappears until the player has the building again. If the unit or building is already in production, it is canceled, and the player gets back what was paid.

Don't use an [upgrade](/keys/powersupbuilding/) as a prerequisite, because it can stop counting when the player places another building. Use the building that the upgrade is placed on.

### Prerequisite groups

A group in `Prerequisite` means that any one building from its list is enough. `Prerequisite=POWER` needs a building from `PrerequisitePower`:

```ini title="rules.ini"
[General]
PrerequisitePower=      ; list of BuildingTypes for the group POWER
PrerequisiteFactory=    ; list of BuildingTypes for the group FACTORY
PrerequisiteBarracks=   ; list of BuildingTypes for the group BARRACKS
PrerequisiteRadar=      ; list of BuildingTypes for the group RADAR
PrerequisiteTech=       ; list of BuildingTypes for the group TECH
PrerequisiteGDIFactory= ; list of BuildingTypes for the group GDIFACTORY
PrerequisiteNodFactory= ; list of BuildingTypes for the group NODFACTORY
```

Add every new power plant, war factory, barracks, radar and tech center to its list, without spaces after the commas. If `firestrm.ini` has the same list, it replaces the one in `rules.ini`, so add them there too.

There are no other groups, and you can't add any.

## Owners

A factory can only build units and buildings that have an owner in common with it:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType, also the factory
Owner=                  ; list of countries from [Houses]
DoubleOwned=no          ; boolean, the first 31 countries are owners, not in missions

[General]
MultiMCV=no             ; boolean, removes the extra rule for buildings
```

For units, the country of the player doesn't matter. Someone who captures an enemy war factory can build the enemy's vehicles there, if they have the prerequisites.

Buildings have an extra rule: the country of the player who built the Construction Yard or its MCV also has to be one of their owners. This doesn't change when the Construction Yard is captured. With `MultiMCV=yes`, only the `Owner` of the Construction Yard and of the building matter.

## Build limits

You can limit how many units or buildings of one type a player can build:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
BuildLimit=2147483647   ; integer, the default is no limit
```

| `BuildLimit` | Limit |
| --- | --- |
| `1` or more | This many at the same time. When one is lost, the player can build another |
| `0` | Players can't build it |
| `-1` or less | As many in the whole match as the number without its minus sign, even if they are lost |

For walls, [upgrades](/keys/powersupbuilding/) and everything with [`Insignificant=yes`](/keys/insignificant/#scope-aircrafttype), only a negative limit works. Units and buildings with [`DontScore=yes`](/keys/dontscore/) aren't counted by either limit.

When a positive limit is reached, the cameo turns dark. When a negative one is used up, the cameo disappears.

## New factories

A factory is a building with `Factory`:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Factory=                ; UnitType, InfantryType, AircraftType or BuildingType
Owner=                  ; list of countries, one in common with its units
```

You can add a second building for the same units, such as another war factory. But units with the first war factory in their `Prerequisite` still need that one. Give them a [group](/systems/production/#prerequisite-groups) such as `FACTORY` instead, and add the new building to the list of the group.

A player's factory doesn't produce anything while it is switched off. Low power only [makes it slower](/systems/power/).

### Vehicles

A building with `Factory=UnitType` puts finished vehicles on a free cell beside it, on the side of its rally point if there is room. With `WeaponsFactory=yes`, they appear inside, and drive out when the door is open:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Factory=                ; UnitType for vehicles
WeaponsFactory=no       ; boolean, vehicles drive out through a door
DeployTime=0            ; float, minutes at 15 fps, to open or close the door
```

```ini title="art.ini"
[SOMEBUILDING]
Foundation=1x1          ; width x height in cells, 4x3 for WeaponsFactory
DoorAnim=               ; filename, without extension, SHP of the door
DoorStages=0            ; integer, frames of the door
```

Without `WeaponsFactory`, any foundation works. Use this for naval yards: ships then appear on a water cell beside the building. If there is no free cell, the vehicle waits.

### Infantry

`Factory=InfantryType` is enough for a barracks. Infantry then leaves through the first free cell around the building. You can choose which cell is tried first:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Factory=                ; InfantryType for infantry
GDIBarracks=no          ; boolean, tries cell G first
NODBarracks=no          ; boolean, tries cell N first
ExitCoord=0,0,0         ; X,Y,Z, leptons, moves the point where they appear
```

With `Foundation=3x2`, the two cells are here:

```text
# # #
# # #
. G N
```

The top left cell in this picture is the top corner of the building on the screen.

Each setting only works if its cell is outside the foundation, so neither works with `3x3`.

### Aircraft

A new aircraft normally appears on its factory, or on another free one that can build it. If all of them are occupied, it flies in from the edge of the map:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Factory=                ; AircraftType for aircraft
Helipad=no              ; boolean, aircraft can land on it
UnitReload=no           ; boolean, reloads their ammo

[SOMEAIRCRAFT]          ; AircraftType
Dock=                   ; list of BuildingTypes to land on
```

To let aircraft land and reload there, set [`Helipad=yes`](/keys/helipad/) and [`UnitReload=yes`](/keys/unitreload/), and add the building to [`Dock`](/keys/dock/) of the aircraft.

### Construction Yards

A new Construction Yard has to be in `BuildConst`. Otherwise players who have no other one can't build anything with it, unless [`MultiMCV=yes`](/keys/multimcv/) is set:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Factory=                ; BuildingType for buildings
ConstructionYard=no     ; boolean, set it for every Construction Yard
Owner=                  ; list of countries, one in common with its buildings
UndeploysInto=          ; UnitType, its MCV

[SOMEVEHICLE]           ; UnitType, the MCV
DeploysInto=            ; BuildingType, the Construction Yard

[AI]
BuildConst=             ; list of BuildingTypes, all Construction Yards
```

Don't write spaces after the commas in `BuildConst`.

## Several factories

Players normally build one vehicle, one infantry unit, one aircraft and one building at a time, regardless of how many factories they have. More factories can shorten the build time instead:

```ini title="rules.ini"
[General]
MultipleFactory=1       ; float, build time multiplier, 0 has no effect
MultipleFactoryCap=0    ; integer, how many factories count, 0 is no limit
```

Every factory after the first one multiplies the [build time](/systems/production/#build-time) by `MultipleFactory`. Only factories for the same [production category](/systems/production/#production-categories) are counted together, so a naval yard with [`Naval=yes`](/keys/naval/#scope-buildingtype) normally doesn't speed up tanks.

### Primary factory

A player with several factories for the same units can choose where finished units come out: a click on a selected factory makes it the primary factory for everything that it builds. It shows the word "Primary" while it is selected. Another click undoes this.

Without a primary factory, units come out of the one that was built last. If the exit is blocked, vehicles and infantry use the nearest other factory that is free.

Each [production category](/systems/production/#production-categories) has its own primary factory. A captured factory is no longer primary.

## Production categories

Production categories let players build a base defense and another building at the same time, or a ship and a tank:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
ProductionCategory=     ; production category, the default is in the table

[SOMEBUILDING]          ; BuildingType with Factory
FactoryCategories=      ; list of production categories, see the table
```

Without these settings, units, buildings and factories have these categories:

| Category | Units and buildings | Factories |
| --- | --- | --- |
| `Default` | All except vehicles with [`Naval=yes`](/keys/naval/#scope-unittype) | All except vehicle factories with [`Naval=yes`](/keys/naval/#scope-buildingtype) |
| `Naval` | Vehicles with `Naval=yes` | Vehicle factories with `Naval=yes` |
| `Defense` | None | Construction Yards |

To let players build base defenses at the same time as other buildings, set `ProductionCategory=Defense` on each defense. The Construction Yard needs no change, unless it has its own `FactoryCategories`.

You can add more categories in [`[ProductionCategories]`](/formats/rules-registries/#production-categories). For these, set `FactoryCategories` on a factory too. Otherwise nobody can build them, and in missions the AI stops building its base when it reaches such a building.

## Cost

Players pay for a unit or building while it is being built, not when they order it:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Cost=0                  ; integer, credits
```

The cost is multiplied by the `Cost` of the player's [difficulty level](/keys/cost/#scope-difficulty-settings). In skirmish and multiplayer, it is also multiplied by the `Cost` of their [country](/keys/cost/#scope-housetype). Neither changes the build time.

## Free units

A building can come with a free unit, such as a refinery with its harvester:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
FreeUnit=               ; UnitType, InfantryType or AircraftType
Cost=0                  ; integer, credits, include the cost of the unit
```

The owner gets the unit when the buildup of the building ends. Vehicles and infantry appear near the building, and aircraft on top of it. If there is no room, the owner gets the `Cost` of the unit instead.

Buildings that are already on the map at the start don't give a free unit, and neither does capturing one.

## Build time

The build time depends on the cost and on these settings:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Cost=0                  ; integer, credits

[General]
BuildSpeed=1            ; float, higher is slower
WallBuildSpeedCoefficient=.5 ; float, multiplier for buildings with Wall=yes
GameSpeedBias=1         ; float, higher is slower, but units move faster
```

Everything is built in 54 steps:

```text
frames     = Cost × BuildSpeed × 0.9 × multipliers
per step   = frames / 54, rounded down, at least 1 and at most 255
build time = per step × 54
```

The multipliers are:

- the `BuildTime` of the [difficulty level](/keys/buildtime/#scope-difficulty-settings) and, in skirmish and multiplayer, of the [country](/keys/buildtime/#scope-housetype)
- `GameSpeedBias`
- [`MultipleFactory`](/keys/multiplefactory/), once for each factory after the first one
- `WallBuildSpeedCoefficient` for walls
- during [low power](/systems/power/#build-speed), 1 / the build speed

The game also rounds down to whole frames several times on the way.

## Build queue

While a unit is being built, the player can already order more:

```ini title="rules.ini"
[General]
MaximumQueuedObjects=5  ; integer, plus the one being built, 0 is no queue
```

Infantry, vehicles and aircraft have separate queues, and so do the [production categories](/systems/production/#production-categories) of each. The Sidebar page lists what the [clicks](/systems/sidebar/#clicks) on a cameo do. Canceling a type removes the queued ones first, then the one being built.

Buildings can't be queued. The player has to place or cancel the finished building before ordering the next one of the same category.

When the last factory that can build a unit or building is destroyed, sold or captured, production is canceled. The player gets back what they have paid, and everything that can't be built anymore is removed from the queue.

## Rally points

Players can set a rally point for:

- factories for vehicles, infantry and aircraft
- service depots ([`UnitRepair=yes`](/keys/unitrepair/))
- hospitals and armories ([`Hospital=yes`](/keys/hospital/) or [`Armory=yes`](/keys/armory/))

If the building can [undeploy](/keys/undeploysinto/), a click with the force-move key (`Alt` by default) makes it undeploy, and the vehicle drives there. Players can swap the two clicks:

```ini title="sun.ini"
[Options]
AltToRally=no           ; boolean, yes sets rally points with force-move
```

If a vehicle can't get to the rally point of its factory, it normally drives to the nearest cell that it can reach. Aircraft normally ignore a rally point under the [shroud](/keys/movetoshroud/).

Capturing a building removes its rally point. A vehicle factory with [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype) then gets a new one on the water next to it, if there is any, as it also does when it is built.

## Selling

Players can sell buildings, and also vehicles and aircraft on a service depot ([`UnitRepair=yes`](/keys/unitrepair/)). They get back a part of the cost:

```ini title="rules.ini"
[General]
RefundPercent=.5        ; float, share of the cost

[SOMETECHNO]            ; TechnoType
Soylent=-1              ; integer, credits, refund, -1 uses RefundPercent

[SOMEBUILDING]          ; BuildingType
Unsellable=no           ; boolean, players can't sell it

[AudioVisual]
SellSound=              ; VocType
```

A building normally needs a [`Buildup`](/keys/buildup/) animation, or it can't be sold. Buildings with [`UndeploysInto`](/keys/undeploysinto/) can only be sold if they have [`ConstructionYard=yes`](/keys/constructionyard/).

If a building has upgrades, each sale removes the last one, before the building itself can be sold. If a unit is on a service depot, selling the service depot sells the unit first.

[Walls](/systems/walls-and-gates/) can be sold too, but give no refund.

## AI

Production works differently for the AI in a few ways:

- Each of its factories builds one unit at a time. [`AISharedQueues`](/keys/aisharedqueues/) and [`AIParallelProduction`](/keys/aiparallelproduction/) change this.
- It builds units without their [`Prerequisite`](/keys/prerequisite/) and ignores [`BuildLimit`](/keys/buildlimit/), but its [tech level](/systems/production/#tech-level) has to be high enough.
- When one of its factories is destroyed, the unit that it was building is normally canceled and refunded. For players, another factory continues it.

[AI base building](/systems/ai-base-building/) and [AI teams](/systems/ai-team-production/) explain what the AI builds.
