---
enum_id: QuarryType
slug: quarry
title: Quarry target category
summary: What a team looks for on the script mission Attack.
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [quarry]
source_files: [code/quarry.hh, code/quarry.cpp, code/team.cpp]
values:
  - { constant: QUARRY_NONE, value: 0, input: "0", meaning: "Nothing. The team goes on with the next mission." }
  - { constant: QUARRY_ANYTHING, value: 1, input: "1", meaning: "All enemies." }
  - { constant: QUARRY_BUILDINGS, value: 2, input: "2", meaning: "Buildings." }
  - { constant: QUARRY_HARVESTERS, value: 3, input: "3", meaning: "Harvesters, refineries and silos: all vehicles and buildings with `Storage`." }
  - { constant: QUARRY_INFANTRY, value: 4, input: "4", meaning: "Infantry." }
  - { constant: QUARRY_VEHICLES, value: 5, input: "5", meaning: "Vehicles, landed aircraft, and buildings with `UndeploysInto`, except Construction Yards." }
  - { constant: QUARRY_FACTORIES, value: 6, input: "6", meaning: "Buildings with `Factory`." }
  - { constant: QUARRY_DEFENSE, value: 7, input: "7", meaning: "Buildings with a primary weapon." }
  - { constant: QUARRY_THREAT, value: 8, input: "8", meaning: "All enemies, the same as `1`." }
  - { constant: QUARRY_POWER, value: 9, input: "9", meaning: "Power plants: buildings with `Power` above `0`. The team prefers those with more power." }
---

The [leader](/systems/ai-team-production/#choosing-targets) of the team looks for the target, so choose a category that its weapon can hit. If there is no target in this category, the team goes on with the next mission. Make this another [Attack](/mapping/missions/tmission-attack/) mission with `1` for all enemies, so that the team doesn't disband without a fight.

Some leaders choose other targets:

- Engineers of the AI only look for buildings that they can capture, and medics for damaged infantry of their own side.
- If infantry has a weapon against infantry only, with an [`Organic`](/keys/organic/) warhead, the categories `2` (buildings) and `5` (vehicles) usually don't work: the team attacks any enemy on the ground.
