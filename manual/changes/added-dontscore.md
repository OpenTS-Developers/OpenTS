---
title: Exclude objects from scoring
category: feature
release: 0.3.0
targets:
- type: key
  id: DontScore
  effect: added
- type: key
  id: BuildLimit
  effect: changed
- type: system
  id: production
  effect: changed
- type: format
  id: stats-dmp
  effect: changed
- type: system
  id: capture
  effect: changed
- type: system
  id: multiplayer-score-screen
  effect: changed
- type: system
  id: veterancy
  effect: changed
- type: system
  id: diplomacy
  effect: changed
- type: action
  id: TACTION_ALL_CHANGE_HOUSE
  effect: changed
- type: mission
  id: TMISSION_CHANGE_HOUSE
  effect: changed
credit:
- JoyfulShush
---

Building, vehicle, aircraft and infantry types can set `DontScore=yes` in `rules.ini` to keep those objects out of house object totals and both `BuildLimit=` tallies. Destroying one gives no score, kill count, destruction statistic or veterancy, while the object still counts as a loss and still runs destruction handling.

Capturing a marked object still awards the new owner score equal to its cost, but does not add a kill to the owner's count.
