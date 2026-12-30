---
title: Difficulty
summary: "How to make each difficulty level easier or harder, in missions and for the AI in skirmish and multiplayer, and what else depends on it."
category: ai-teams
keys:
  - Airspeed
  - Armor
  - BuildTime
  - CompEasyBonus
  - Cost
  - DestroyWalls
  - Difficulty
  - FirePower
  - Firepower
  - GameSpeedBias
  - Groundspeed
  - MultiplayerAICM
  - PlayerControl
  - ROF
  - RepairDelay
related:
  - type: system
    id: production
  - type: system
    id: repair
  - type: system
    id: ai-team-production
  - type: system
    id: ai-base-building
  - type: system
    id: target-selection
  - type: system
    id: trigger-springing
---

The sections `[Easy]`, `[Normal]` and `[Difficult]` in `rules.ini` make units and buildings stronger or weaker, depending on the difficulty. Their names say how easy the game is for whoever uses the section:

| Chosen difficulty | The player in a mission | The AI | Players in skirmish and multiplayer |
| --- | --- | --- | --- |
| Easy | `[Easy]` | `[Difficult]` | `[Normal]` |
| Normal | `[Normal]` | `[Normal]` | `[Normal]` |
| Hard | `[Difficult]` | `[Easy]` | `[Normal]` |

In a mission, all houses without [`PlayerControl=yes`](/keys/playercontrol/) use the section of the AI, even allied and neutral ones. Set it on the player's house too, because `Player` in `[Basic]` isn't enough. A [launch file](/formats/spawn-ini/#campaign-missions) can set the difficulty of the player and of the AI separately.

To make the hard AI stronger, change `[Easy]`. This also makes missions easier for players who choose Easy. To change the AI only in skirmish and multiplayer, put the section into [`mplayer.ini`](/formats/multiplayer-rules/) instead. A map can have these sections too, but not the second [INI file of a mission](/systems/campaign-progression/).

Always copy the whole section into a map or another rules file, even if you only change one setting. The ones that are missing there [are reset](/formats/ini-syntax/#resetting-keys) to their defaults. In `rules.ini`, keep all three sections, and don't leave one empty. Otherwise all multipliers of this level are `0`: most units can't move, and most weapons do no damage.

## Multipliers

Each difficulty level can change the strength, speed and cost of all units and buildings. `[Easy]` is for the player on Easy and for the hard AI, and `[Difficult]` for the player on Hard and the easy AI:

```ini title="rules.ini"
[Difficult]             ; the same settings in [Normal] and [Easy]
FirePower=1             ; float, damage of weapons
Armor=1                 ; float, above 0, higher: takes less damage
ROF=1                   ; float, time between shots, higher is slower
Groundspeed=1           ; float, speed of vehicles and infantry
Airspeed=1              ; float, speed of aircraft
Cost=1                  ; float, above 0
BuildTime=1             ; float, higher is slower
```

In skirmish and multiplayer, human players always use `[Normal]`. In these games, each value is also multiplied by the setting with the same name in the player's [country](/systems/countries/). The multipliers of the country have no effect in missions. The two speeds and `BuildTime` are multiplied by [`GameSpeedBias`](/keys/gamespeedbias/) too, even in missions.

Damage, speed, cost and time are rounded down to whole numbers, so a small change can have no effect on a low value.

A captured unit or building uses the multipliers of its new owner. In skirmish and multiplayer, the multipliers for the houses `Neutral` and `Special` are always `1`.

## Repairs and walls

Two settings of each difficulty level only change what the AI does. As with the multipliers, `[Difficult]` is for the easy AI, and `[Easy]` for the hard AI:

```ini title="rules.ini"
[Difficult]             ; the same settings in [Normal] and [Easy]
RepairDelay=.02         ; float, minutes at 15 fps, wait before the next repair
DestroyWalls=yes        ; boolean, looks for walls to attack
```

The AI only [repairs its buildings](/systems/ai-base-building/) if its [`IQ`](/keys/iq/) is at least [`RepairSell`](/keys/repairsell/). In skirmish and multiplayer, it always has the highest `IQ`.

## Skirmish and multiplayer

The AI can get extra credits at the start. With several human players, it can play one level harder:

```ini title="rules.ini"
[General]
MultiplayerAICM=        ; list of integers, extra percent, hard, normal, easy AI

[AI]
CompEasyBonus=yes       ; boolean, harder AI with several human players
```

In games with more than one human player, `CompEasyBonus=yes` makes the easy AI play like the normal one, and the normal AI like the hard one. The AI also gets the extra credits of the harder level.

A [launch file](/formats/spawn-ini/#ai-players) can give each AI its own difficulty level.

## AI lists

Several settings of the AI in `[General]` are lists with one value for each difficulty level. The order is always hard, normal and easy AI:

- [`MultiplayerAICM`](/keys/multiplayeraicm/) for extra credits
- how many teams the AI builds and how often, see [AI teams](/systems/ai-team-production/)
- [`AIHateDelays`](/keys/aihatedelays/), how long the AI waits in skirmish and multiplayer before it chooses an enemy that hasn't attacked it
- which targets the AI prefers for its [ion cannon](/systems/superweapons/#ai-ion-cannon-targets)

Always set all three values, or the game can crash.

## Other effects

The difficulty also changes some things that have no setting in these sections:

- In skirmish and multiplayer, a harder AI normally builds more refineries, base defenses and wall towers in its [base](/systems/ai-base-building/).
- In skirmish and multiplayer, the normal and the hard AI try to have two harvesters for each refinery. The easy AI only replaces lost ones until it has one for each, like every AI in missions.
- Vehicles of the easy AI don't drive at attackers to [crush](/keys/crush/) them.
- [AI triggers](/systems/ai-team-production/) can be turned off for each difficulty level.
- [Triggers](/systems/trigger-springing/#difficulty) in a map can be turned off for each level too.
