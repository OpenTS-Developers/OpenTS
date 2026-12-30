---
title: Add DontScore to exclude units and buildings from scoring
category: feature
release: 0.3.0
targets:
- type: key
  id: DontScore
  effect: added
- type: key
  id: BuildLimit
  effect: changed
- type: key
  id: Prerequisite
  effect: changed
- type: key
  id: AuxBuilding
  effect: changed
- type: system
  id: leaving-a-match
  effect: changed
- type: system
  id: production
  effect: changed
- type: system
  id: veterancy
  effect: changed
- type: format
  id: stats-dmp
  effect: changed
- type: format
  id: ai_triggers
  effect: changed
- type: event
  id: TEVENT_UNITS_DESTROYED
  effect: changed
- type: event
  id: TEVENT_BUILDINGS_DESTROYED
  effect: changed
- type: event
  id: TEVENT_ALL_DESTROYED
  effect: changed
- type: event
  id: TEVENT_NOFACTORIES
  effect: changed
- type: event
  id: TEVENT_BUILDING_EXISTS
  effect: changed
- type: event
  id: TEVENT_BUILDING_DOES_NOT_EXIST
  effect: changed
- type: event
  id: TEVENT_NAVAL_UNITS_DESTROYED
  effect: changed
- type: event
  id: TEVENT_LAND_UNITS_DESTROYED
  effect: changed
credit:
- JoyfulShush
---

Units and buildings can now set [`DontScore=yes`](/keys/dontscore/) in `rules.ini`. Destroying one gives no points, kill count, destruction statistic or experience, while it still counts as a loss and still fires destruction triggers.

It is also left out of most house totals, including both `BuildLimit` tallies, `Prerequisite`, `AuxBuilding`, defeat checks, AI trigger conditions and several trigger events. Capturing one still gives the new owner points equal to its cost, without adding a kill or a `BLC?` entry in `stats.dmp`.
