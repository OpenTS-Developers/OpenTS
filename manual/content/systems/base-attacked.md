---
title: AI behavior
summary: "Who the AI attacks, how it defends its base, when it sells everything, and what the IQ of a house changes."
category: ai-teams
keys:
  - AIHateDelays
  - AutoCrush
  - BaseDefenseDelay
  - ComputerBaseDefenseResponse
  - EnemyHouseThreatBonus
  - FireSaleKeepThreshold
  - FireSaleStructureWeight
  - GuardArea
  - Harvester
  - IQ
  - MaxIQLevels
  - Paranoid
  - Production
  - RepairSell
  - Scatter
  - SellBack
  - SuperWeapons
  - SuspendDelay
  - SuspendPriority
  - ThreatPosed
  - ToProtect
related:
  - type: system
    id: target-selection
  - type: system
    id: ai-team-production
  - type: enum
    id: MissionType
---

These settings change how the AI reacts to what other players do, and which things it does automatically. Its attacks come from [AI teams](/systems/ai-team-production/), and what it builds from its [base plan](/systems/ai-base-building/).

## Enemies

The AI has one enemy at a time, the player that it is angriest at:

```ini title="rules.ini"
[General]
AIHateDelays=           ; list of integers, frames, for hard, normal, easy AI
EnemyHouseThreatBonus=0 ; float, higher makes units prefer the enemy
```

Damage to its units and buildings makes the AI angry at the player who did it. If a unit loses half of its health, half of its cost is added to the anger. The anger falls slowly over time. Allies and defeated players are never the enemy.

In skirmish and multiplayer, an AI that nobody has attacked chooses an enemy after the time in `AIHateDelays`, normally the player with the nearest base. When its enemy is defeated, it chooses another one.

In missions, a house normally has no enemy until somebody damages its units or buildings, or a trigger with [Make enemy...](/mapping/actions/taction-make-enemy/) gives it one. Until then, it doesn't use superweapons, and [AI triggers](/systems/ai-team-production/#conditions) with attack teams don't start.

The enemy determines:

- which AI triggers can start, because most of their conditions check the enemy
- which player's buildings the AI's ion cannon and missiles are [aimed at](/systems/superweapons/#ai-superweapons)
- whose buildings teams prefer when their script tells them to attack a [certain type of building](/reference/enums/target-property/)
- who can be attacked by teams with [`OnlyTargetHouseEnemy=yes`](/keys/onlytargethouseenemy/)

The AI's units also attack other players, such as those who come close to them.

### AI alliances

AI players can join forces against all other players during a match:

```ini title="rules.ini"
[AI]
Paranoid=yes            ; boolean
```

With `yes`, all AI players ally with each other and declare war on all human players when one of these things happens:

- An AI player is defeated.
- A human player makes a new alliance during the match.

This also breaks alliances from the start of the match. If players should be able to play in a team with the AI, set `Paranoid=no`, or their AI allies turn against them.

In missions, only certain [trigger actions](/keys/paranoid/) cause this.

## Defending the base

When an enemy's infantry or vehicle attacks a building of the AI, the AI sends units against the attacker:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
ThreatPosed=0           ; integer, 0 or more, for attackers and defenders
ToProtect=no            ; boolean, yes: also when this unit is attacked

[AI]
ComputerBaseDefenseResponse=3 ; integer, 0 or more, higher sends more

[General]
BaseDefenseDelay=.25    ; float, minutes at 15 fps, before it sends more
```

It sends up to six units, stopping when their combined `ThreatPosed` exceeds the attacker's `ThreatPosed` × `ComputerBaseDefenseResponse`. The `ThreatPosed` of units that already attack this attacker counts too. If the attacker has `ThreatPosed=0`, the AI doesn't send any, and units with `ThreatPosed=0` are never sent.

The AI prefers units that are near and fast and have a high `ThreatPosed`. It only sends infantry and vehicles that:

- can damage the attacker with their primary weapon
- can get to the attacked building or unit
- aren't harvesting or attacking something armed
- aren't in a team, unless it has [`IsBaseDefense=yes`](/keys/isbasedefense/#scope-teamtype)
- can be [recruited](/systems/ai-team-production/#recruiting) by teams
- in missions, are on a unit mission with [`Recruitable=yes`](/keys/recruitable/)

In missions, the AI doesn't send help to buildings and units with a primary weapon, such as base defenses.

### Paused teams

When the AI has to defend its base, it takes the units out of its teams and pauses these teams:

```ini title="rules.ini"
[General]
SuspendPriority=20      ; integer, for teams with a lower Priority
SuspendDelay=2          ; float, minutes at 15 fps, pause of these teams
```

This happens to all teams whose TeamType has a [`Priority`](/keys/priority/#scope-teamtype) below `SuspendPriority`, even on their way to an attack or with [`IsBaseDefense=yes`](/keys/isbasedefense/#scope-teamtype). The default `Priority` is `7`. With the default `SuspendPriority` of `20`, an attack on the base stops every team with a `Priority` below `20`. To let a team continue, set its `Priority` to at least `SuspendPriority`, or lower `SuspendPriority`.

It also happens if the AI then finds no units to send, or if the attacker has [`ThreatPosed=0`](/keys/threatposed/).

After the pause, teams that had already started their script are removed. The others continue to recruit.

## Fire sale

In skirmish and multiplayer, an AI that has lost all buildings with [`Factory`](/keys/factory/) sells the rest of its base and orders all of its units to hunt. In a Short Game, it can keep one building, because players without buildings are normally defeated there:

```ini title="rules.ini"
[AI]
FireSaleKeepThreshold=8   ; integer, forces needed to keep one building
FireSaleStructureWeight=2 ; integer, how much each building adds to them
```

Each of its infantry units and vehicles on the map adds `1` to the forces, and aircraft add nothing. If the forces fall below `FireSaleKeepThreshold` later, the AI also sells the last building.

A fire sale doesn't start in the first 900 frames of a match or in the 900 frames after an attack on one of the AI's buildings. On maps with [`UseMPAIBaseNodes=yes`](/keys/usempaibasenodes/) and in missions, only the trigger action [Fire Sale...](/mapping/actions/taction-fire-sale/) or the [mission of a team](/mapping/missions/tmission-fire-sale/) with the same name starts one. These don't wait for the 900 frames.

Buildings without a [`Buildup`](/keys/buildup/) can't be sold. The AI can also sell buildings when it is [short of money](/systems/ai-base-building/#selling-and-rebuilding).

## IQ

The `IQ` of a house determines what its AI does automatically. The other settings are the lowest `IQ` for each of these things:

```ini title="rules.ini"
[IQ]
MaxIQLevels=5           ; integer, the highest IQ
Production=5            ; integer
SuperWeapons=4          ; integer
GuardArea=4             ; integer
RepairSell=3            ; integer
Harvester=3             ; integer
Scatter=3               ; integer
AutoCrush=2             ; integer
SellBack=2              ; integer, a tech level instead of an IQ
```

```ini title="map file"
[SOMEHOUSE]             ; house in a mission
IQ=0                    ; integer, up to MaxIQLevels
```

| Setting | What the AI does from this `IQ` on |
| --- | --- |
| `Production` | Builds its base and units without waiting for a trigger |
| `SuperWeapons` | Uses its superweapons. This is only checked in missions |
| `GuardArea` | Its idle armed units switch to [`Area Guard`](/systems/target-selection/#area-guard) instead of `Guard` |
| `RepairSell` | Repairs damaged buildings, and sells badly damaged ones when it is short of money |
| `SellBack` | For these sales, the [`TechLevel`](/keys/techlevel/#scope-house-per-scenario) of the house also has to be at least this high |
| `Harvester` | Replaces lost harvesters |
| `Scatter` | Its units [scatter from threats](/systems/movement-and-terrain/#scattering) |
| `AutoCrush` | Its vehicles drive over attackers that they can [crush](/systems/movement-and-terrain/#crushing) |

In skirmish and multiplayer, all AI players have the `IQ` in `MaxIQLevels`. A setting above `MaxIQLevels` normally turns the behavior off for them.

In missions, each house needs its own `IQ`. Don't set one for the player's house, because it has some of these effects there too: from `RepairSell` on, the player's buildings are repaired and even sold automatically, from `Scatter` on, the units scatter without an order, and from `GuardArea` on, vehicles chase enemies.
