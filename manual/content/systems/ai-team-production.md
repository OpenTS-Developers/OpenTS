---
title: AI teams
summary: "How the AI chooses which teams to create, where it gets their units, and what the teams do on the map."
category: ai-teams
keys:
  - Aggressive
  - AITriggerFailureWeightDelta
  - AITriggerSuccessWeightDelta
  - AITriggerTrackRecordCoefficient
  - Annoyance
  - AreTeamMembersRecruitable
  - Autocreate
  - AvoidThreats
  - DissolveUnfilledTeamDelay
  - FillEarliestTeamProbability
  - Full
  - Group
  - GuardSlower
  - House
  - IgnoreGlobalAITriggers
  - IonImmune
  - IsBaseDefense
  - LeadershipRating
  - Loadable
  - Max
  - MaximumAIDefensiveTeams
  - MinimumAIDefensiveTeams
  - OnlyTargetHouseEnemy
  - OnTransOnly
  - PatrolScan
  - Priority
  - RatioAITriggerTeam
  - Recruiter
  - Reinforce
  - Script
  - Stray
  - Suicide
  - Tag
  - TaskForce
  - TeamDelays
  - TotalAITeamCap
  - TransportsReturnOnUnload
  - UseMinDefenseRule
  - VeteranLevel
  - Waypoint
related:
  - type: system
    id: ai-base-building
  - type: system
    id: base-attacked
  - type: system
    id: difficulty
  - type: format
    id: ai_triggers
  - type: format
    id: teamtypes
  - type: format
    id: taskforces
  - type: format
    id: scripts
  - type: action
    id: TACTION_BEGIN_AI_TRIGGERS
  - type: action
    id: TACTION_STOP_AI_TRIGGERS
  - type: action
    id: TACTION_SET_AI_TRIGGER_TEAM_RATIO
  - type: mission
    id: TMISSION_SUCCESS
---

To make the AI attack with certain units, you need four things in `ai.ini` or in a map:

- A [TaskForce](/mapping/task-forces/) lists the units and how many of each.
- A [script](/mapping/scripts/) lists what they do, one mission after the other.
- A [TeamType](/mapping/team-types/) puts the two together and has all other settings of the team.
- An [AI trigger](/mapping/ai-triggers/) tells the AI when it can create a team of this TeamType.

This team attacks a refinery of the enemy and then everything else:

```ini title="ai.ini"
[TaskForces]
500=REFINERYFORCE       ; any number that the list doesn't have yet

[REFINERYFORCE]
Name=Refinery attack
0=3,SMECH               ; 3 Wolverines
1=2,MMCH                ; 2 Titans

[ScriptTypes]
500=REFINERYSCRIPT

[REFINERYSCRIPT]
Name=Refinery attack
0=46,131073             ; attack the nearest refinery
1=49,0                  ; Success, the team has done its job
2=0,1                   ; attack anything

[TeamTypes]
500=REFINERYTEAM

[REFINERYTEAM]
Name=Refinery attack
TaskForce=REFINERYFORCE
Script=REFINERYSCRIPT
Max=1                   ; one team at a time, AI triggers need this setting
```

It also needs a line in `[AITriggerTypes]` with `REFINERYTEAM` as its first TeamType. When the AI chooses this AI trigger, it creates the team. The team takes units that the AI already has, and the AI builds the missing ones. When the team is complete, it starts its script.

In a map, trigger actions such as [Create Team](/mapping/actions/taction-create-team/) can also create teams, without an AI trigger.

## AI triggers

Each AI checks its AI triggers at regular intervals. It chooses one that it can use at the moment and creates one team, or two if the AI trigger has two TeamTypes.

```ini title="rules.ini"
[General]
TeamDelays=             ; list of integers, frames, between two checks
```

```ini title="map file"
[Basic]
IgnoreGlobalAITriggers=no ; boolean, yes: only uses AI triggers of the map

[SOMEHOUSE]             ; a house in a mission
RatioAITriggerTeam=100  ; integer, percent, chance to use them at each check
```

`TeamDelays` and the other lists on this page need three values, for the hard, the normal and the easy [AI](/systems/difficulty/), in this order.

### Activation

AI triggers are turned off at the start of a game:

- **In skirmish and multiplayer,** they are turned on for an AI when its MCV deploys. If your map gives the AI a finished base without an MCV, use the action below.
- **In missions,** turn them on for a house with the action [AI triggers begin...](/mapping/actions/taction-begin-ai-triggers/).

An AI trigger that is defined in a map also has to be [enabled there](/mapping/ai-triggers/#ai-triggers-in-maps). A house that a player controls never uses AI triggers.

### Conditions

Normally, the AI can use an AI trigger if all of this is true:

- It is enabled, and its [condition, side, owner and difficulty levels](/mapping/ai-triggers/) fit.
- The AI has a factory for every unit of the TaskForces. In missions, a unit that it can recruit is enough too. In skirmish and multiplayer, it is also below the [`BuildLimit`](/keys/buildlimit/) of these units.
- The tech level of the AI is at least as high as the `TechLevel` of every unit.
- The AI is below its [limits](/systems/ai-team-production/#limits-for-teams).
- The AI has an enemy, or the AI trigger is [defensive](/systems/ai-team-production/#defensive-teams).

In skirmish and multiplayer, the AI chooses an enemy after a while. In missions, a house usually gets one when it is attacked, or from the action [Make enemy...](/mapping/actions/taction-make-enemy/). [AI behavior](/systems/base-attacked/) has the details.

The AI chooses at random from the AI triggers that it can use. One with twice the [weight](/systems/ai-team-production/#weights) is chosen twice as often.

## Limits for teams

Two settings limit how many teams the AI creates from AI triggers:

```ini title="rules.ini"
[General]
TotalAITeamCap=         ; list of integers, all teams of an AI together
```

```ini title="ai.ini"
[SOMETEAM]              ; TeamType
Max=0                   ; integer, teams of this type, -1 is no limit
```

AI triggers can't use a TeamType without `Max`, because the default of `0` allows no teams.

For `TotalAITeamCap`, all teams of the AI count, even incomplete ones and those from trigger actions. An AI trigger with two TeamTypes can exceed it by one. Trigger actions ignore both limits.

If the AI chooses an AI trigger while a team of one of its TeamTypes is still waiting to start, it creates nothing until the next check.

### Defensive teams

The AI can call the units of a defensive team when its [base is attacked](/systems/base-attacked/#defending-the-base). The team still needs a script, such as `11,10`, with which its units guard the area. An AI trigger is defensive if all its TeamTypes are.

```ini title="ai.ini"
[SOMETEAM]              ; TeamType
IsBaseDefense=no        ; boolean, yes: a defensive team
Max=0                   ; integer, 0: AI triggers never create it
```

```ini title="rules.ini"
[General]
MinimumAIDefensiveTeams= ; list of integers, not above the maximum
MaximumAIDefensiveTeams= ; list of integers
UseMinDefenseRule=yes   ; boolean, yes: the minimum has to be reached first
```

With `UseMinDefenseRule=yes`, the AI only uses defensive AI triggers while it has fewer defensive teams than the minimum. So every side normally needs a defensive AI trigger that it can use, or its AI never attacks, unless the minimum is `0`. With more defensive teams than the maximum, the AI only uses the other AI triggers.

When the AI reaches `TotalAITeamCap` and about half of its teams or more are defensive, it disbands the oldest defensive team to make room for another one.

## Weights

The AI learns which attacks work: after a success, the weight of an AI trigger normally goes up, and after a failure it goes down.

```ini title="rules.ini"
[General]
AITriggerSuccessWeightDelta=1 ; float, added to the weight after a success
AITriggerFailureWeightDelta=-1 ; float, negative, added after a failure
AITriggerTrackRecordCoefficient=1 ; float, how much earlier failures count
```

A team is a success if its script got to the mission [Success](/mapping/missions/tmission-success/) before the team was gone. Everything else is a failure, even if the team destroyed a whole base. So put `49,0` into the script right after the most important attack. The team then goes on with the next mission.

If most of the earlier results were the same, the weight changes faster. It stays between the minimum and the maximum in the [line of the AI trigger](/mapping/ai-triggers/#weights).

A result changes the weight for all AIs. It counts for every AI trigger that has the TeamType as its first one, even if a trigger action created the team. In a new game or mission, all weights start again. Saved games keep them.

## Recruiting

A new team has no units. It recruits units that the AI already has. If the TeamType has a [`Waypoint`](/keys/waypoint/), the nearest ones to it are chosen, otherwise those nearest to the members of the team.

```ini title="ai.ini"
[SOMETEAM]              ; TeamType
Priority=7              ; integer, takes units from teams with a lower number
Autocreate=no           ; boolean, which field of the units in a map counts
AreTeamMembersRecruitable=yes ; boolean, no: AI triggers can't use them again
```

It can't recruit units inside transports, docked units, aircraft without ammo, or units that are on a [mission](/systems/target-selection/#unit-missions) with `Recruitable=no`.

If a unit in your map should stay out of all teams, such as a guard of the base, set the last two fields of its line in the map file to `0`. Each field is for certain teams: the first for those with `Autocreate=no`, the second for those with `Autocreate=yes`. For teams from AI triggers, only the second one counts, because the AI sets `Autocreate=yes` for every TeamType that it uses.

### Groups

A team can be limited to certain units, such as the ones that you placed on the map for it:

```ini title="map file"
[SOMETEAM]              ; TeamType
Group=-1                ; integer, -1: the group of the TaskForce, -2: all units
Recruiter=no            ; boolean, yes: recruits units of all groups

[SOMETASKFORCE]         ; TaskForce
Group=-1                ; integer, used if the TeamType has -1
```

A team only recruits units that have the same group. Units get their group from their line in the map file, from the action [Set Group ID](/mapping/actions/taction-set-group-id/), or from the last team that they joined.

All units that the AI builds have the group `-1`. So a team with a group from `0` on can't use them: unless there are enough units of its group on the map, it never becomes complete. Set `Recruiter=yes` if the AI has to build units for it.

## Building units for teams

The AI builds the units that its teams are missing, usually for the oldest team first:

```ini title="rules.ini"
[General]
FillEarliestTeamProbability= ; list of integers, percent, for the oldest team
DissolveUnfilledTeamDelay=5000 ; integer, frames, for teams without any units
```

For each unit, the AI needs a factory, enough credits for the full cost, and a tech level at least as high as the unit's `TechLevel`. It ignores the [prerequisites](/keys/prerequisite/).

A team waits until it is complete before it starts its script. In skirmish and multiplayer, it disbands after `DissolveUnfilledTeamDelay` if it has no units. With even one unit, it waits for the others without a time limit, and it counts toward the [limits](/systems/ai-team-production/#limits-for-teams) all the time. So only use units that the AI can build and afford.

In missions, a house only builds units if its production is turned on: by an [`IQ`](/keys/iq/) of at least [`Production`](/keys/production/), by the actions [Production Begins...](/mapping/actions/taction-begin-production/) or [Auto Base Building...](/mapping/actions/taction-base-building/), or by the script mission [Begin production](/mapping/missions/tmission-begin-production/). Houses of a country with [`MultiplayPassive=yes`](/keys/multiplaypassive/) never build any.

## Replacing losses

Normally, a team that has started its script goes on with the units that are left, and it is gone when the last one is destroyed. It can also get new units:

```ini title="ai.ini"
[SOMETEAM]              ; TeamType
Reinforce=no            ; boolean, yes: replaces its losses
```

With `Reinforce=yes`, a team of the AI recruits replacements while it goes on, and the AI builds them if necessary.

If only a third of the team or less is left, it normally returns to a safe place in its base and waits until it is complete again. Then it starts its script **from the beginning**. So only use this setting with scripts that can be repeated. A team of only two units already returns after its first loss.

## Why the AI doesn't create a team

For every team that an AI trigger creates, the [debug log](/using/debug-logging/) has a line with the `Name` of the TeamType: `Creating a new team named 'Refinery attack'.`

If this line is missing, check these points:

- AI triggers are [turned on](/systems/ai-team-production/#activation) for the AI.
- In a map, a new AI trigger is listed in [`[AITriggerTypesEnable]`](/mapping/ai-triggers/#ai-triggers-in-maps).
- The [fields](/mapping/ai-triggers/#fields) for skirmish, side and difficulty levels fit. In missions, the owner has to fit too.
- `Max` is [at least `1`](/systems/ai-team-production/#limits-for-teams), or negative.
- The AI has a [factory](/systems/ai-team-production/#conditions) for every unit of the TaskForce, or in missions, a unit that it can recruit.
- Every unit has a [`TechLevel`](/keys/techlevel/) that the AI has reached. A new unit without this setting has `255`, and with `-1` the AI can't build it.
- The AI has an [enemy](/systems/ai-team-production/#conditions), unless the AI trigger is defensive.
- The AI has enough [defensive teams](/systems/ai-team-production/#defensive-teams), or can create them.
- `TotalAITeamCap` isn't [reached](/systems/ai-team-production/#limits-for-teams), and no other team of the same TeamType is waiting for units.
- In missions, there aren't too many teams of this TeamType yet: `Max` counts the teams of all houses together.
- The [weight](/mapping/ai-triggers/#weights) is at least `1`.

If the team was created but never starts, it is still waiting for units:

- In missions, [production](/systems/ai-team-production/#building-units-for-teams) is turned on for the house.
- The AI has enough credits.
- The TeamType and its TaskForce have no [`Group`](/systems/ai-team-production/#groups), or the TeamType has `Recruiter=yes`. Otherwise it needs enough units of this group.
- The [TaskForce](/mapping/task-forces/) lists each unit only once.

## TeamTypes

A TeamType sets the units of a team, what they do, and who owns them:

```ini title="ai.ini"
[SOMETEAM]              ; TeamType
TaskForce=              ; TaskForce, required, the units
Script=                 ; ScriptType, required, what the team does
House=                  ; country or spawn house, only for trigger actions
Waypoint=               ; waypoint letters, mainly for reinforcements
Tag=                    ; TagType, attached to every unit of the team
OnTransOnly=no          ; boolean, yes: Tag only for units with Passengers
```

If an [AI trigger](/systems/ai-team-production/#ai-triggers) should use the TeamType, also set [`Max`](/keys/max/). With the default of `0`, it never does.

Teams of an AI trigger belong to the AI that uses the trigger. Teams that a trigger action creates belong to the `House` of their TeamType, regardless of the owner of the trigger.

With a `Tag`, triggers in a map can react to what happens to the units. Each team gets a tag that all its units share, so a trigger that springs only once does so once per team.

Several TeamTypes can use the same TaskForce or script.

## What a team does

When all units of a team are there, they gather and start the [script](/mapping/scripts/). It is a list of missions, and the team executes one after the other. After the last one, the team disbands. Its units stay on the map, guard or harvest, and other teams can recruit them.

The end of the script determines what becomes of the units:

| Last line | What happens |
| --- | --- |
| [`0,1`](/mapping/missions/tmission-attack/) | The team attacks one enemy after the other. When it finds no more targets, it disbands |
| [`11,14`](/mapping/missions/tmission-do/) | Each unit hunts for enemies by itself. The team doesn't go on after the mission `11`, so any line below it is ignored |
| [`3`](/mapping/missions/tmission-move/) with a waypoint outside the playable area | The units leave the map |

For an AI trigger, the script also needs the mission [Success](/mapping/missions/tmission-success/) at the point where the team has done its job. Otherwise, every team counts as a [failure](/systems/ai-team-production/#weights), even if it wins.

Losses normally don't stop a team. It only gets new units with [`Reinforce=yes`](/systems/ai-team-production/#replacing-losses), and then it can also stop and wait for them.

### Units that leave

A unit can leave its team while the others go on:

- The player gives it an order, except to deploy or unload.
- It doesn't find a way to its destination. So put only units that can get to the same places into a TaskForce.
- It enters an aircraft during the script. After unloading, it no longer follows the script.
- The mission [Unload](/mapping/missions/tmission-unload/) releases it. Its argument sets which units leave.
- A team with a higher [`Priority`](/keys/priority/#scope-teamtype) recruits it.

When the base of the AI is [attacked](/systems/base-attacked/), teams with a low `Priority` can lose all their units.

## Choosing targets

On the script mission [Attack](/mapping/missions/tmission-attack/), one unit chooses the target for the whole team. This is the leader, normally the unit with the highest `LeadershipRating`:

```ini title="rules.ini"
[SOMETECHNO]            ; InfantryType, UnitType or AircraftType
LeadershipRating=5      ; integer, highest in the team is the leader

[AI]
PatrolScan=.016         ; float, minutes at 15 fps, at least .0012, on patrol
```

```ini title="ai.ini"
[SOMETEAM]              ; TeamType
OnlyTargetHouseEnemy=no ; boolean, yes: script only targets the AI's enemy
```

The leader looks for enemies on the whole map. The script can limit this to a [category](/reference/enums/quarry/), such as factories. The leader normally only chooses a target that its weapons can hit and that it can get to, and its [target preferences](/systems/target-selection/#target-preferences) apply. Units that can't hit the target go with the team and attack other enemies nearby.

If the leader finds no target, the team skips the mission.

:::caution
Don't let an engineer, a medic or unarmed infantry lead a team that should attack, because they look for other targets or none. Give the units that should choose the target a higher `LeadershipRating`.
:::

On the mission [Patrol to waypoint](/mapping/missions/tmission-patrol/), the leader only looks for enemies within its [`GuardRange`](/keys/guardrange/), or within the range of its weapon if that is `0`. The team attacks what it finds, then goes on to the waypoint.

## Teams under attack

When an enemy damages a unit of a team, normally the whole team attacks this enemy and then goes on with its script. You can change this:

```ini title="ai.ini"
[SOMETEAM]              ; TeamType
Suicide=no              ; boolean, yes: ignores attackers, follows its script
Annoyance=no            ; boolean, yes: stops and gathers when it is attacked
Aggressive=no           ; boolean, yes: units can fight while others move on
AvoidThreats=no         ; boolean, yes: avoids dangerous areas on its way
```

Even with these defaults, the team doesn't turn on an aircraft, or on an enemy that none of its units can hit. It also ignores new attackers while it is fighting an armed enemy that has the team in range.

Use `Suicide=yes` for a team that shouldn't be distracted on the way to its target.

When a team moves, units that have a target are normally ordered to move on. With `Aggressive=yes`, they can stay and fight while the others go on without them, so the team can arrive with fewer units.

## Staying together

The units of a team drive or walk at their own speed and don't wait for each other on the way. But the team normally only starts its next mission when all of them have arrived, so the slowest unit determines how long it takes.

```ini title="rules.ini"
[General]
Stray=2                 ; float, cells, above 0, applies to all teams
```

Units that are farther than `Stray` from the center of the team are sent back to it when the team gathers. It is also how close they have to get to their destination.

To let fast and slow units arrive together, put several [Move to waypoint](/mapping/missions/tmission-move/) missions with short distances into the script. The team then waits for its slowest unit at each waypoint.

## Reinforcements

The trigger actions [Reinforcement (team)](/mapping/actions/taction-reinforcements/) and [Reinforcement (team) at waypoint](/mapping/actions/taction-reinforcements-special/) bring a team of new units, which nobody has to build. It starts its script immediately:

```ini title="map file"
[SOMETEAM]              ; TeamType
House=                  ; country or spawn house, required, gets the units
Waypoint=               ; waypoint letters, units come from the nearest edge
VeteranLevel=1          ; integer, 0 to 3, rank of the units, 2 is veteran
Full=no                 ; boolean, yes: harvesters arrive with a full load
```

The TeamType also needs a [`TaskForce` and a `Script`](/systems/ai-team-production/#teamtypes).

With the first action, the units normally come from the edge of the map that is nearest to the `Waypoint`, or from the [`Edge`](/keys/edge/) of their owner if there is none. With the second one, they appear at the waypoint in the action. If the team has a transport, the other units normally [arrive inside](/systems/transports/#ai-and-reinforcements).

The player's units follow the script too, but the player can give them orders at any time. If the units only have to drive to a place, one [Move to waypoint](/mapping/missions/tmission-move/) mission is enough.

`VeteranLevel` and `Full` have no effect on units that the AI builds or already has.
