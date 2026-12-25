---
title: Skip buildings a team cannot reach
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

The team script actions Attack enemy building and Moveto enemy building picked a building in any movement zone, so a team on an island could be sent after a building across the water that none of its members could reach. They now skip a building that no member of the team can reach or, through its type's `TargetZoneScan=`, may target from its own zone. Members that burrow or fly reach every building. When no building is left, the team takes the next line of its script.
