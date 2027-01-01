---
title: Fix teams being sent to buildings that they can't reach
category: fix
release: 0.3.0
targets:
- type: mission
  id: TMISSION_ATTACK_BUILDING_WITH_PROPERTY
  effect: changed
- type: mission
  id: TMISSION_MOVETO_BUILDING_WITH_PROPERTY
  effect: changed
credit: [ZivDero]
---

The script missions [Attack enemy building](/mapping/missions/tmission-attack-building-with-property/) and [Moveto enemy building](/mapping/missions/tmission-moveto-building-with-property/) could choose a building across the water that no unit in the team could get to. Now they ignore a building unless at least one unit can get there or is allowed to choose it by its [`TargetZoneScan`](/keys/targetzonescan/). Units that fly or travel underground can get to every building. If no building is left, the team goes on with the next line of its script.
