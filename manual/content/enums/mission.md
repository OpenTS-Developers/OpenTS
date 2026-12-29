---
enum_id: MissionType
slug: mission
title: Mission
summary: What a unit or building does, such as guarding, moving or hunting for enemies.
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [mission]
source_files: [code/mission.hh, code/_mission.cpp]
values:
  - { constant: MISSION_SLEEP, value: 0, input: "0", meaning: "`Sleep`: does nothing. Aircraft in the air switch to `Guard`." }
  - { constant: MISSION_ATTACK, value: 1, input: "1", meaning: "`Attack`: attacks its target." }
  - { constant: MISSION_MOVE, value: 2, input: "2", meaning: "`Move`: moves to its destination." }
  - { constant: MISSION_QMOVE, value: 3, input: "3", meaning: "`QMove`: the same as `Move`." }
  - { constant: MISSION_RETREAT, value: 4, input: "4", meaning: "`Retreat`: infantry and vehicles go to the edge of the map and leave it. Aircraft do nothing." }
  - { constant: MISSION_GUARD, value: 5, input: "5", meaning: "`Guard`: attacks [enemies nearby](/systems/target-selection/#guarding)." }
  - { constant: MISSION_STICKY, value: 6, input: "6", meaning: "`Sticky`: like `Guard`, but doesn't move to targets that it finds." }
  - { constant: MISSION_ENTER, value: 7, input: "7", meaning: "`Enter`: enters a transport or building." }
  - { constant: MISSION_CAPTURE, value: 8, input: "8", meaning: "`Capture`: captures its target." }
  - { constant: MISSION_HARVEST, value: 9, input: "9", meaning: "`Harvest`: harvesters collect Tiberium." }
  - { constant: MISSION_GUARD_AREA, value: 10, input: "10", meaning: "`Area Guard`: guards an area. It also follows enemies, and [can return](/systems/target-selection/#area-guard) afterward." }
  - { constant: MISSION_RETURN, value: 11, input: "11", meaning: "`Return`: does nothing." }
  - { constant: MISSION_STOP, value: 12, input: "12", meaning: "`Stop`: does nothing." }
  - { constant: MISSION_AMBUSH, value: 13, input: "13", meaning: "`Ambush`: does nothing. The AI's units switch to `Hunt` when a player discovers them." }
  - { constant: MISSION_HUNT, value: 14, input: "14", meaning: "`Hunt`: looks for enemies on the whole map and attacks them." }
  - { constant: MISSION_UNLOAD, value: 15, input: "15", meaning: "`Unload`: transports let their passengers out." }
  - { constant: MISSION_SABOTAGE, value: 16, input: "16", meaning: "`Sabotage`: enters its target to destroy it, for example with C4." }
  - { constant: MISSION_CONSTRUCTION, value: 17, input: "17", meaning: "`Construction`: a building plays its buildup." }
  - { constant: MISSION_DECONSTRUCTION, value: 18, input: "18", meaning: "`Selling`: a building is sold or undeploys." }
  - { constant: MISSION_REPAIR, value: 19, input: "19", meaning: "`Repair`: a vehicle drives to a building of the type in [`RepairBay`](/keys/repairbay/). Buildings use the `Repair` mission to repair or heal units." }
  - { constant: MISSION_RESCUE, value: 20, input: "20", meaning: "`Rescue`: the AI's units defend a building or unit that is attacked." }
  - { constant: MISSION_MISSILE, value: 21, input: "21", meaning: "`Missile`: a building launches a missile or fires an EMP cannon." }
  - { constant: MISSION_HARMLESS, value: 22, input: "22", meaning: "`Harmless`: the same as `Sleep`, but with the settings in `[Harmless]`." }
  - { constant: MISSION_OPEN, value: 23, input: "23", meaning: "`Open`: a gate opens and closes again." }
  - { constant: MISSION_PATROL, value: 24, input: "24", meaning: "`Patrol`: moves to its destination and attacks enemies on the way." }
---

These are the missions of single units and buildings. The [missions of a script](/mapping/missions/), which are for teams, have other numbers.

The numbers are for the script mission [Do this](/mapping/missions/tmission-do/) and the trigger action [All Assign Mission](/mapping/actions/taction-all-assign-mission/). The names are for the [units in a map file](/formats/scenario-objects/) and the [sections in `rules.ini`](/systems/target-selection/#unit-missions).

In scripts and triggers, these are the most useful ones:

- `5` (Guard) and `10` (Area Guard) for units that should defend a place
- `14` (Hunt) for units that should attack
- `6` (Sticky) for units that shouldn't leave their place. Scripts and triggers can't give them another mission while they stand still
- `9` (Harvest) for harvesters
- `15` (Unload) for transports
- `0` (Sleep) for units that should wait until a trigger action such as [Wakeup self](/mapping/actions/taction-wakeup-self/) wakes them. This doesn't work for units in a team, because the script puts them to sleep again

`Attack`, `Move`, `Enter`, `Capture`, `Sabotage` and `Patrol` need a target or a destination, which scripts and triggers can't set this way. The missions `17`, `18`, `21` and `23` are only for buildings.

:::caution
Never give units the mission `18`. They stop doing anything and ignore all orders for the rest of the game.
:::

Units in a team can't leave the map with `Retreat`. Send the team to a waypoint outside the playable area with [Move to waypoint](/mapping/missions/tmission-move/).
