---
title: Add Salvo for aircraft, and fix hovering aircraft that used no ammo
category: feature
release: 0.3.0
targets:
- type: key
  id: Salvo
  effect: added
- type: key
  id: CurleyShuffle
  effect: changed
credit:
- JoyfulShush
---

[`Salvo`](/keys/salvo/) sets how many shots an aircraft can fire with one round of ammo. If it strafes, this is the most shots that it tries to fire in one strafing run.

With [`CurleyShuffle=no`](/keys/curleyshuffle/), a hovering aircraft could go on firing from one position without using any ammo. Now it uses one round at the start of each salvo.
