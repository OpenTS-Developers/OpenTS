---
title: AI base building
summary: "How to make the AI build a new building, how it plans its base and chooses power plants, base defenses and walls, and when it repairs or sells buildings."
category: ai-teams
keys:
  - AdvancedPowerPlant
  - AIAlternateProductionCreditCutoff
  - AIBaseDefenseCoefficient
  - AIBaseDefensePlaceholders
  - AIBaseDefensesWithWalls
  - AIBaseSpacing
  - AIBuildsWalls
  - AIBuildThis
  - AIHarvestersPerRefinery  
  - AINavalYardAdjacency
  - AINavalYardMinimumWater
  - AIOneHarvesterInSingleplayer
  - AIParallelProduction
  - AIRepairBaseNodes
  - AISharedQueues
  - AIUseTurbineUpgradeProbability
  - AIWallDefense
  - AIWallDefenseCoefficient
  - AIWallTowers
  - BuildBarracks
  - BuildConst
  - BuildPower
  - BuildRadar
  - BuildRefinery
  - BuildTech
  - BuildWeapons
  - ConcreteWalls
  - ConditionRed
  - CreditReserve
  - EWGates
  - GDIBaseDefenseCoefficient
  - GDIPowerPlant
  - GDIPowerTurbine
  - GDIWallDefense
  - GDIWallDefenseCoefficient
  - Helipad
  - IQ
  - IsBaseDefense
  - MaximumBaseDefenseValue
  - MultiplayPassive
  - NodAdvancedPower
  - NodAIBuildsWalls
  - NodBaseDefenseCoefficient
  - NodeCount
  - NodRegularPower
  - NSGates
  - Owner
  - PlacementDelay
  - PowersUpBuilding
  - PowerTurbine
  - Prerequisite
  - RegularPowerPlant
  - RepairDelay
  - RepairSell
  - SellBack
  - TechLevel
  - UseMPAIBaseNodes
  - WaterBound
  - Weeder
related:
  - type: system
    id: ai-team-production
  - type: system
    id: base-attacked
  - type: system
    id: production
  - type: system
    id: walls-and-gates
---

The AI builds its base from a list of buildings, the base plan. In skirmish and multiplayer, it makes this plan itself when its MCV deploys, or when it takes over for a player who has left. In missions, the plan is [part of the map](/systems/ai-base-building/#base-plans-in-maps).

For a new building that the AI should build by itself, set [`AIBuildThis=yes`](/keys/aibuildthis/). The section [Base plan](/systems/ai-base-building/#base-plan) has the other conditions. Some buildings need something else:

| Building | What the AI needs |
| --- | --- |
| Construction Yard, refinery, barracks, war factory, radar, tech center | Also an entry in a [building list](/systems/ai-base-building/#building-lists) |
| Power plant | A [setting for its side or an entry in `BuildPower`](/systems/ai-base-building/#power-plants), but not `AIBuildThis` |
| Base defense | [`IsBaseDefense=yes`](/systems/ai-base-building/#base-defenses) instead of `AIBuildThis` |
| Wall and gate | An entry in the [lists for walls and gates](/systems/ai-base-building/#walls) |
| Naval yard | Enough [water](/systems/ai-base-building/#naval-yards) near its base |

The AI only builds while it has a building from [`BuildConst`](/keys/buildconst/), normally its Construction Yard. Countries with [`MultiplayPassive=yes`](/keys/multiplaypassive/) never build a base.

The AI builds units for its [AI teams](/systems/ai-team-production/).

## Harvesters

Before the AI attempts to build an AI team, it always first checks if it has sufficient [harvesters](/keys/harvester/#scope-global-rules) and whether it should build more, if it can. The maximum amount of harvesters an AI should build is based on the number of refineries that it has and a multiplier, as follows:

* In a skirmish, the AI checks the [AIHarvestersPerRefinery](/keys/aiharvestersperrefinery/) list value corresponding to the AI's difficulty level.
* In a campaign mission, the AI checks the [AIOneHarvesterInSingleplayer](/keys/aioneharvesterinsingleplayer/) key. If it is on, then it always produces one harvester per refinery regardless of difficulty. Otherwise, it falls back to the [AIHarvestersPerRefinery](/keys/aiharvestersperrefinery/) list above, similarly to skirmish games.

```ini title="rules.ini"
[AI]
AIHarvestersPerRefinery=2,2,1     ; list of integers, one per difficulty level. How many harvesters the AI should build per refinery for its difficulty level.
AIOneHarvesterInSingleplayer=yes  ; boolean, yes: the AI will always create one harvester per refinery, regardless of difficulty
```

## Base plan

In skirmish and multiplayer, the AI plans one of each building that meets these conditions:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
AIBuildThis=no          ; boolean, yes: the AI can plan it
Owner=                  ; list of countries, including the AI's country
TechLevel=255           ; integer, not above the tech level of the match
Prerequisite=           ; list of BuildingTypes or groups, all in the plan too
```

If the AI doesn't build a new building, check its prerequisites first. Each of them has to be in the plan as well, so it usually needs `AIBuildThis=yes` too. Groups such as `BARRACKS` have [their own lists](/systems/ai-base-building/#building-lists) for the AI.

If the building has its own [`ProductionCategory`](/keys/productioncategory/), the AI also needs a [factory for this category](/systems/production/#production-categories). Without one, it can get stuck at this building.

The plan starts with the Construction Yard and a power plant. The other buildings come after their prerequisites. As far as these allow it, the barracks and the war factory come first, and the rest is roughly in the order of `[BuildingTypes]`.

Some buildings are planned more than once, or not always:

- Buildings with [`Helipad=yes`](/keys/helipad/): 2 to 4, at random.
- Refineries: the [hard AI](/systems/difficulty/) normally plans two more, the normal AI one more.
- Buildings with [`Weeder=yes`](/keys/weeder/#scope-buildingtype): only if there is a veinhole monster on the map.
- Buildings with the IDs `GAPLUG2`, `GAPLUG3` and `GAPLUG4`: with Firestorm, the AI skips one of the three at random. These IDs are fixed in the game.

There is no setting for the number of other buildings. The AI adds [power plants](/systems/ai-base-building/#power-plants), [base defenses](/systems/ai-base-building/#base-defenses) and [walls](/systems/ai-base-building/#walls) by their own rules.

### Building lists

These lists tell the AI which buildings serve as its country's barracks, war factories and so on:

```ini title="rules.ini"
[AI]
BuildConst=             ; list of BuildingTypes, all Construction Yards
BuildPower=             ; list of BuildingTypes, first power plant of a base
BuildRefinery=          ; list of BuildingTypes, all refineries
BuildBarracks=          ; list of BuildingTypes for the group BARRACKS
BuildWeapons=           ; list of BuildingTypes for the group FACTORY
BuildRadar=             ; list of BuildingTypes for the group RADAR
BuildTech=              ; list of BuildingTypes for the group TECH
```

Don't write spaces after the commas.

If you add a country, every list normally needs a building that has this country in its [`Owner`](/keys/owner/). If a list has several of them, the AI normally uses the first one.

The lists don't put a building into the [base plan](/systems/ai-base-building/#base-plan). All of these buildings, even the Construction Yard, also need `AIBuildThis=yes` and the other conditions there. The only exception is the first power plant.

If no building fits for a group, the AI doesn't plan anything that has this group as a `Prerequisite`. The AI ignores the group `POWER`, and it can always build things that need a Construction Yard from `BuildConst`. `GDIFACTORY` and `NODFACTORY` use the same lists as for players.

For players, the groups have [other lists](/systems/production/#prerequisite-groups), such as `PrerequisiteBarracks`. Add a new building to both.

## Base plans in maps

In a mission, the base plan of the AI is in the section of its house. Without one, it builds no base. Each building in the plan is called a base node. Maps for skirmish and multiplayer can have plans too, one for each starting position:

```ini title="map file"
[Basic]
UseMPAIBaseNodes=no     ; boolean, yes: uses the plans in [Spawn1] to [Spawn8]

[SOMEHOUSE]             ; house of a mission, or [Spawn1] to [Spawn8]
NodeCount=0             ; integer, number of base nodes
000=                    ; BuildingType,X,Y, first base node, then 001 and so on
```

`[Spawn1]` is for whoever starts at waypoint `0`, and `[Spawn8]` for waypoint `7`.

The AI builds the buildings in the order listed:

```ini title="map file"
[GDI]
NodeCount=7
000=GACNST,54,71        ; Construction Yard
001=GAPOWR,58,71        ; power plant
002=GAPILE,54,75        ; barracks
003=PROC,0,0            ; refinery, the AI finds a place
004=GACTWR,0,0          ; component tower
005=-1,0,0              ; base defense, here an upgrade for the tower
006=-3,0,0              ; walls
```

`X,Y` is the top cell of the building's foundation. If the house already has this building there at the start, it doesn't build another one. An upgrade gets a separate line with the cell of the building that it is placed on.

These lines have a number in place of the building:

| Line | Meaning |
| --- | --- |
| `-1,0,0` | A [base defense](/systems/ai-base-building/#base-defenses). The AI chooses which one and where. If it can't build any at this moment, it skips the line for good, so put it after the buildings that the defenses need |
| `-2,0,0` | The end: the AI doesn't build anything after this line |
| `-3,0,0` | [Walls](/systems/ai-base-building/#walls) around the buildings from the lines before it. The AI builds them after all other lines, so it never does with a `-2` in the plan |

### Map plan rules

With a [plan from the map](/systems/ai-base-building/#base-plans-in-maps), the AI follows some different rules:

- It also builds buildings that don't meet the conditions for the [base plan](/systems/ai-base-building/#base-plan), such as `AIBuildThis` and `Prerequisite`. Only the base defenses that it chooses for `-1` need the right `TechLevel` and `Prerequisite`.
- It doesn't add power plants, so put enough of them into the plan.
- It doesn't sell its base when it can't pay for a new refinery or harvester, or when it has lost all factories.
- If a base defense is destroyed, it builds the same one again at the same place.

### AI in missions

In a mission, the AI doesn't start to build until one of these is true:

- The [`IQ`](/keys/iq/) of its house is at least [`Production`](/keys/production/) in `[IQ]`.
- A trigger of the house has executed the action [Auto Base Building...](/mapping/actions/taction-base-building/) with `1`.
- Any trigger has executed the action [Production Begins...](/mapping/actions/taction-begin-production/) for the house.
- One of its teams has executed the mission [Begin production](/mapping/missions/tmission-begin-production/).

It also needs more than 10 credits, even for a free building.

## Placement

The AI places new buildings near its Construction Yard and leaves some space between them:

```ini title="rules.ini"
[AI]
AIBaseSpacing=1         ; integer, cells, space on each side of a building

[General]
PlacementDelay=.05      ; float, minutes at 15 fps, waits this long if blocked
```

Each building has its own space, so between two of them, there are normally at least twice as many free cells as `AIBaseSpacing`. If there isn't enough room, the AI builds closer, even without any space.

It normally doesn't build on ground that is more than 2 levels higher or lower than its Construction Yard. The [build area](/systems/base-adjacency/#build-area) of players doesn't matter for the AI.

If its own or allied units are in the way, they are told to move, and the AI tries again after `PlacementDelay`. If something else blocks the place, such as an enemy unit or a tree, the AI gets the credits back and looks for another place. Blocked walls and gates are left out.

If a [plan in the map](/systems/ai-base-building/#base-plans-in-maps) gives a cell for a building, the AI builds it there if nothing blocks the place, regardless of the space and the height. [Naval yards](/systems/ai-base-building/#naval-yards) have their own rules.

## Power plants

If the next building would use more power than the AI has left, it builds a power plant first. These settings determine which one:

```ini title="rules.ini"
[SOMESIDE]              ; side from [Sides]
RegularPowerPlant=      ; BuildingType
AdvancedPowerPlant=     ; BuildingType, preferred to RegularPowerPlant
PowerTurbine=           ; BuildingType, upgrade for RegularPowerPlant

[SOMEPOWERPLANT]        ; BuildingType, the RegularPowerPlant
Upgrades=0              ; integer, how many turbines fit on it

[SOMETURBINE]           ; BuildingType, the PowerTurbine
PowersUpBuilding=       ; BuildingType, the RegularPowerPlant

[General]
AIUseTurbineUpgradeProbability=1 ; float, 0 to 1, chance of PowerTurbine
GDIPowerPlant=          ; BuildingType, older RegularPowerPlant, first side
GDIPowerTurbine=        ; BuildingType, older PowerTurbine, first side
NodRegularPower=        ; BuildingType, older RegularPowerPlant, second side
NodAdvancedPower=       ; BuildingType, older AdvancedPowerPlant, second side
```

The AI builds the first of these that is possible:

1. `PowerTurbine`, if one of its `RegularPowerPlant` buildings has room for an upgrade. `AIUseTurbineUpgradeProbability` is the chance that it does this.
2. `AdvancedPowerPlant`, if it has the buildings in its `Prerequisite`.
3. `RegularPowerPlant`.
4. For a side without a `RegularPowerPlant`, the first building in [`BuildPower`](/keys/buildpower/) that has its country in `Owner`.

The first power plant of a base always comes from `BuildPower`, so for a new side, an entry there is enough. None of these power plants needs `AIBuildThis=yes`.

Low power alone isn't a reason for the AI to build a power plant. If its base is finished, it only replaces those that are destroyed.

With a [plan from the map](/systems/ai-base-building/#base-plans-in-maps), the AI doesn't add any power plants.

## Base defenses

The AI adds base defenses to its [base plan](/systems/ai-base-building/#base-plan). The more its other buildings cost, the more defenses it plans. It chooses them from the buildings with `IsBaseDefense=yes`:

```ini title="rules.ini"
[SOMEBUILDING]              ; BuildingType
IsBaseDefense=no            ; boolean, yes: also needs a Primary weapon

[SOMESIDE]                  ; side from [Sides]
AIBaseDefenseCoefficient=1  ; float, higher for more defenses
AIBaseDefensePlaceholders=2 ; integer, defenses at the end, first side: 3
AIBaseDefensesWithWalls=no  ; boolean, default of the second side: yes

[AI]
MaximumBaseDefenseValue=60  ; integer, highest rating of a defense
GDIBaseDefenseCoefficient=  ; float, older setting for the first side
NodBaseDefenseCoefficient=  ; float, older setting for the second side
```

The AI can build a defense if its country is in the `Owner`, its [tech level](/systems/production/#tech-level) is high enough and it has the buildings in the `Prerequisite`.

With an `AIBaseDefenseCoefficient` of `1`, the first defense comes after buildings for about 3500 credits, and another one for about every 1500 credits after that. The Construction Yard and the defenses themselves don't count. The coefficient multiplies the number of defenses.

At the end of the plan, the easy AI adds the number of defenses in `AIBaseDefensePlaceholders`, the normal AI twice and the hard AI three times as many. If the side builds [walls](/systems/ai-base-building/#walls), this only happens with `AIBaseDefensesWithWalls=yes`.

The AI prefers the part of its base with the weakest defenses, and builds what is missing there most: a defense against aircraft, vehicles or infantry. If it has several to choose from, it picks one at random, but cheap and strong ones more often. When a defense is destroyed, the AI normally chooses again, so it can build a different one in another place.

[Base plans in maps](/systems/ai-base-building/#base-plans-in-maps) have a line for each defense. `AIBaseDefenseCoefficient` and the two settings below it don't apply there, and a destroyed defense is replaced by the same one.

## Walls

As the last part of its base plan, the AI builds a wall with gates around its base, if `AIBuildsWalls` is `yes` both in `[General]` and for its side:

```ini title="rules.ini"
[General]
AIBuildsWalls=yes           ; boolean, no: for no side
NodAIBuildsWalls=           ; boolean, older setting for the second side

[SOMESIDE]                  ; side from [Sides]
AIBuildsWalls=yes           ; boolean

[AI]
ConcreteWalls=              ; list of BuildingTypes, walls
EWGates=                    ; list of BuildingTypes, gates, foundation 3x1
NSGates=                    ; list of BuildingTypes, gates, foundation 1x3
```

From each of the three lists, the AI uses the first building with its country in `Owner`. Every country whose side builds walls needs one in each list. Write the lists without spaces after the commas.

The wall is a rectangle around the buildings of the base, with the space of [`AIBaseSpacing`](/keys/aibasespacing/) in between. Buildings that the AI adds later can be outside. The wall has gaps where something is in the way, such as at slopes, water, cliffs, trees and other buildings.

A straight piece of at least 5 cells normally gets a gate in the middle, and most shorter pieces aren't built. `EWGates` is for the north and south sides of the base, where the wall runs from east to west, and `NSGates` for the other two.

The lists only determine what the AI builds. What else a new gate needs is on [Walls and gates](/systems/walls-and-gates/).

In [base plans in maps](/systems/ai-base-building/#base-plans-in-maps), a line with `-3` adds the wall, regardless of `AIBuildsWalls`.

## Wall towers

Base defenses can also be upgrades for a tower. If a side has a tower in `AIWallTowers`, its AI normally builds one for each defense that it plans, and puts an upgrade on it:

```ini title="rules.ini"
[SOMESIDE]                  ; side from [Sides]
AIWallTowers=               ; list of BuildingTypes, first side: WallTower
AIWallDefense=0             ; float, towers in the wall
AIWallDefenseCoefficient=0  ; float, more of them for a harder AI

[SOMETOWER]                 ; BuildingType, a tower in AIWallTowers
Upgrades=0                  ; integer, set it to 1, except on the WallTower

[SOMEUPGRADE]               ; BuildingType
PowersUpBuilding=           ; BuildingType, the tower
IsBaseDefense=no            ; boolean, yes: the AI can choose this upgrade

[AI]
GDIWallDefense=             ; float, older setting for the first side
GDIWallDefenseCoefficient=  ; float, older setting for the first side
```

The AI uses the first tower in the list with its country in `Owner`. It chooses the upgrade in the same way as other [base defenses](/systems/ai-base-building/#base-defenses). As long as it can build one of the upgrades for this tower, it normally builds no other base defenses.

In [base plans in maps](/systems/ai-base-building/#base-plans-in-maps), add the tower with the cell `0,0` and a line with `-1,0,0` after it. The AI then chooses the upgrade and the place.

If the AI also builds [walls](/systems/ai-base-building/#walls), it puts more of these towers into the wall, where the base has the weakest defenses. There is one for every 5 cells of wall, up to this maximum, rounded down:

| AI | Most towers in the wall |
| --- | --- |
| Easy | `AIWallDefense` + `AIWallDefenseCoefficient` |
| Normal | `AIWallDefense` + 2 × `AIWallDefenseCoefficient` |
| Hard | `AIWallDefense` + 3 × `AIWallDefenseCoefficient` |

## Naval yards

The AI builds a naval yard only where there is enough water close to its base. These settings are for all buildings with [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype):

```ini title="rules.ini"
[AI]
AINavalYardAdjacency=20     ; integer, cells, how far from its other buildings
AINavalYardMinimumWater=128 ; integer, cells, size of the connected water
```

Like any other building, the naval yard has to be in the [base plan](/systems/ai-base-building/#base-plan). At least one side of the naval yard has to be completely open to the water, and there has to be some space between it and other buildings. A higher [`AIBaseSpacing`](/keys/aibasespacing/) makes both harder. If there are several places, the AI chooses the one closest to its Construction Yard.

If there is no place, the AI goes on with its other buildings and looks again later, because its base may have grown closer to the water.

In [base plans in maps](/systems/ai-base-building/#base-plans-in-maps), a naval yard with a cell is built there if it fits, regardless of these two settings.

## Production

Each factory of the AI works independently, and units and buildings are normally built at the same time:

```ini title="rules.ini"
[General]
AIAlternateProductionCreditCutoff=1000 ; integer, credits
AISharedQueues=         ; list of names such as Building, only one at a time

[SOMEBUILDING]          ; BuildingType with Factory
AIParallelProduction=no ; boolean, yes: one for each category at a time
```

In skirmish and multiplayer, an AI with fewer credits than `AIAlternateProductionCreditCutoff` takes turns between buildings and units.

An AI with two war factories builds two vehicles at a time. In the same way, two Construction Yards can build the same building twice, although it is only planned once. `AISharedQueues=Building,Defense` prevents this.

A factory for several [production categories](/systems/production/#production-categories) normally still builds only one thing at a time. With `AIParallelProduction=yes`, it builds one for each category, such as a base defense and another building.

## AI building repair

The AI repairs its damaged buildings automatically if it has enough credits:

```ini title="rules.ini"
[AI]
CreditReserve=1000      ; integer, credits, minimum to start a repair
AIRepairBaseNodes=no    ; boolean, yes: also what the AI builds in missions

[IQ]
RepairSell=3            ; integer, minimum IQ, not above MaxIQLevels
```

In skirmish and multiplayer, this applies to all of its buildings. In a mission, the [`IQ`](/keys/iq/) of the house has to be at least `RepairSell`, and the AI only repairs:

- buildings in `[Structures]` of the map with a `1` in the repair field, the second to last of the line
- buildings that it has captured
- buildings that it has built during the mission, with `AIRepairBaseNodes=yes`
- a Construction Yard that its MCV has deployed into

[`RepairDelay`](/keys/repairdelay/) sets how long the AI waits before it starts the next repair. Cost and speed are the same as for [players](/systems/repair/#building-repair).

With fewer credits than `CreditReserve`, the AI may [sell a damaged building](/systems/ai-base-building/#selling-and-rebuilding) instead.

## Selling and rebuilding

If a building from the base plan is destroyed or sold, the AI builds it again before it goes on with the plan. For this, it needs a building from [`BuildConst`](/keys/buildconst/).

In a mission, a building that stands on the map from the start is only rebuilt if the [plan](/systems/ai-base-building/#base-plans-in-maps) has a line for it, with the same cell. The rebuild field in `[Structures]` isn't enough.

The AI sells buildings in these cases:

- **Damaged buildings:** if the AI has fewer credits than [`CreditReserve`](/keys/creditreserve/), it sells buildings with less health than [`ConditionRed`](/keys/conditionred/) that an enemy has damaged. The tech level of the AI has to be at least [`SellBack`](/keys/sellback/), and its `IQ` at least [`RepairSell`](/keys/repairsell/). It doesn't sell Construction Yards, buildings with a tag or buildings with [`Repairable=no`](/keys/repairable/). In a mission, the building also needs a `1` in the sell field in `[Structures]`, which is after the tag, unless the AI has built it during the mission.
- **No income:** if the AI lacks a refinery or a harvester and can't afford to replace the missing one, it sells buildings starting at the end of the plan until it can afford the replacement.
- **Captured buildings:** in skirmish and multiplayer, it normally sells every building that it captures, except a Construction Yard if it has no other one of this type.
- **No factories:** if it has lost all of its factories, it can [sell the whole base](/systems/base-attacked/#fire-sale) and attack.

With a plan from the map, the AI doesn't sell its base in the cases "No income" and "No factories".

A building without a [`Buildup`](/keys/buildup/) animation is never sold.
