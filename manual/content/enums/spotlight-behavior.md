---
enum_id: LightBehaviorType
slug: spotlight-behavior
title: Spotlight behavior
summary: "How the spotlight of a building moves: sweeping, circling, following a unit, or off."
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [spotlight-behavior]
source_files: [code/blight.hh, code/blight.cpp, code/building.cpp]
values:
  - { constant: LIGHT_BEHAVIOR_NONE, value: 0, input: "0", meaning: "The beam is held in place and not drawn at all." }
  - { constant: LIGHT_BEHAVIOR_SWEEP, value: 1, input: "1", meaning: "The beam sweeps back and forth across an arc centered on the building's facing." }
  - { constant: LIGHT_BEHAVIOR_CIRCLE, value: 2, input: "2", meaning: "The beam travels around the building at a constant rate." }
  - { constant: LIGHT_BEHAVIOR_FOLLOW, value: 3, input: "3", meaning: "The beam follows the nearest non-allied infantry or vehicle in or next to the beam's cell at the moment the mode is set." }
---

The building needs [`HasSpotlight=yes`](/keys/hasspotlight/). Its spotlight sweeps unless the map sets something else. Choose the behavior in the line of the building under `[Structures]`, here `2` for a circling spotlight:

```ini title="map file"
[Structures]
0=GDI,GASPOT,256,50,60,0,None,0,0,1,0,2,None,None,None,0,0
```

The behavior is the value before the three `None`. To change it during the mission, use the trigger action [Change Light Behavior](/mapping/actions/taction-change-spotlight-behavior/).

Only a sweeping spotlight can [set off a trigger](/systems/lighting/#spotlight-triggers) when it finds an enemy.

Only use `0` to `3`. With any other number, the beam is visible but doesn't move.

## Following a unit

`3` only works if there is a unit to follow when the behavior is set. This can be a vehicle or infantry that isn't allied to the building's owner, in the cell of the light or next to it. Otherwise the spotlight normally sweeps. So it is best to set `3` with a trigger, when the [spotlight finds an enemy](/systems/lighting/#spotlight-triggers).

The spotlight doesn't notice aircraft or units on bridges. It goes back to sweeping when the unit:

- is destroyed
- is [`SpotlightMovementRadius`](/keys/spotlightmovementradius/) or further away from the building
- cloaks, burrows or gets into a transport
- gets another owner
