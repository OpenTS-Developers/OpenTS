---
title: Add trigger events for destroyed ships and land units
category: feature
release: 0.3.0
targets:
- type: event
  id: TEVENT_NAVAL_UNITS_DESTROYED
  effect: added
- type: event
  id: TEVENT_LAND_UNITS_DESTROYED
  effect: added
- type: event
  id: TEVENT_COMPARE_GLOBAL_WITH_CONSTANT
  effect: added
- type: event
  id: TEVENT_COMPARE_GLOBAL_WITH_GLOBAL
  effect: added
- type: event
  id: TEVENT_COMPARE_GLOBAL_WITH_LOCAL
  effect: added
- type: event
  id: TEVENT_GLOBAL_EQUALS_CONSTANT
  effect: added
- type: event
  id: TEVENT_GLOBAL_EQUALS_GLOBAL
  effect: added
- type: event
  id: TEVENT_GLOBAL_EQUALS_LOCAL
  effect: added
- type: event
  id: TEVENT_GLOBAL_GREATER_THAN_CONSTANT
  effect: added
- type: event
  id: TEVENT_GLOBAL_GREATER_THAN_GLOBAL
  effect: added
- type: event
  id: TEVENT_GLOBAL_GREATER_THAN_LOCAL
  effect: added
- type: event
  id: TEVENT_GLOBAL_LESS_THAN_CONSTANT
  effect: added
- type: event
  id: TEVENT_GLOBAL_LESS_THAN_GLOBAL
  effect: added
- type: event
  id: TEVENT_GLOBAL_LESS_THAN_LOCAL
  effect: added
- type: event
  id: TEVENT_COMPARE_LOCAL_WITH_CONSTANT
  effect: added
- type: event
  id: TEVENT_COMPARE_LOCAL_WITH_GLOBAL
  effect: added
- type: event
  id: TEVENT_COMPARE_LOCAL_WITH_LOCAL
  effect: added
- type: event
  id: TEVENT_LOCAL_EQUALS_CONSTANT
  effect: added
- type: event
  id: TEVENT_LOCAL_EQUALS_GLOBAL
  effect: added
- type: event
  id: TEVENT_LOCAL_EQUALS_LOCAL
  effect: added
- type: event
  id: TEVENT_LOCAL_GREATER_THAN_CONSTANT
  effect: added
- type: event
  id: TEVENT_LOCAL_GREATER_THAN_GLOBAL
  effect: added
- type: event
  id: TEVENT_LOCAL_GREATER_THAN_LOCAL
  effect: added
- type: event
  id: TEVENT_LOCAL_LESS_THAN_CONSTANT
  effect: added
- type: event
  id: TEVENT_LOCAL_LESS_THAN_GLOBAL
  effect: added
- type: event
  id: TEVENT_LOCAL_LESS_THAN_LOCAL
  effect: added
credit:
- ZivDero
---

[Destroyed, Units, Naval...](/mapping/events/tevent-naval-units-destroyed/) (`81`) is true while a house has no vehicles with [`MovementZone=Water` or `WaterBeach`](/keys/movementzone/). [Destroyed, Units, Land...](/mapping/events/tevent-land-units-destroyed/) (`82`) is true while it has no infantry and no other vehicles, including deployed ones. Units with [`Insignificant=yes`](/keys/insignificant/) don't count for either event.

Some vehicles change their type during the game, such as trucks of a team that are loaded or empty. If only one of the two types has `Insignificant=yes`, the vehicle now counts by the type that it has at the moment.

The events `56` to `79` now have their names from Vinifera, but they still don't work: they always count as true.
