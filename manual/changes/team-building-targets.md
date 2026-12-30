---
title: Fix teams being sent to buildings that aren't placed yet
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

The script missions [Attack enemy building](/mapping/missions/tmission-attack-building-with-property/) and [Moveto enemy building](/mapping/missions/tmission-moveto-building-with-property/) could choose a building that its owner hadn't placed yet. Now they only choose buildings on the map. If there is none of this type, the team goes on with the next line of its script.
