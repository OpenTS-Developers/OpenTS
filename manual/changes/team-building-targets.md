---
title: Fix team scripts targeting structures before placement
category: fix
release: 0.3.0
targets:
- type: mission
  id: TMISSION_ATTACK_BUILDING_WITH_PROPERTY
  effect: changed
- type: mission
  id: TMISSION_MOVETO_BUILDING_WITH_PROPERTY
  effect: changed
credit:
- Rampastring
---

Teams ordered to attack or move to an enemy building of a specified type could pick one still awaiting placement. Both script missions now choose only active structures on the map and advance to the next script line if none qualify.
