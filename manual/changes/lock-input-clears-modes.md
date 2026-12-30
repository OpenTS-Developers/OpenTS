---
title: Fix the placement grid and the sell or repair cursor staying active after Lock input
category: fix
release: 0.1.0
targets:
- type: action
  id: TACTION_LOCK_INPUT
  effect: changed
credit: [ZivDero, tomsons26]
---

[Lock input](/mapping/actions/taction-lock-input/) now stops the placement of a building. The building is still finished, and the player can place it later. Lock input also ends the repair, sell, power and waypoint modes, and they don't come back after [Unlock input](/mapping/actions/taction-unlock-input/). Before, all of them were still active after the scene.
