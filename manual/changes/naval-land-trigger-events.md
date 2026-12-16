---
title: Add trigger events for destroyed naval and land units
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
- type: event
  id: TEVENT_BUILDING_DOES_NOT_EXIST
  effect: added
credit:
- ZivDero
---

Event 81 is satisfied while the named house owns no vehicles whose `MovementZone` is `Water` or `WaterBeach`. Event 82 is satisfied while it owns no infantry and no other vehicles. A vehicle whose type changes between one with `Insignificant=yes` and one without, as a team's loaded and empty trucks can, is now counted by its current type in the house's vehicle total.

Events 56 to 80 are now named after Vinifera's events, such as Compare Global with Constant and Building does not exist. OpenTS does not implement them, and a map that uses one behaves as before: the event counts as satisfied whenever its trigger is examined.
