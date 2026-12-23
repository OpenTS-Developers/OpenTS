---
title: Fix landed aircraft taking too much damage from explosions
category: fix
release: 0.3.0
targets:
- type: system
  id: warheads
  effect: changed
credit:
- DerFlammenwerfer
---

For all aircraft, only half of the distance to the [explosion](/systems/warheads/#explosion-damage) counted, even on the ground. Now this is only the case in the air.

Explosions now also damage units and buildings that are exactly 1.5 cells away.
