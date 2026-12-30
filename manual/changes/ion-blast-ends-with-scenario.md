---
title: Fix the shock wave of an ion cannon continuing on the next map
category: fix
release: 0.3.0
targets:
- type: system
  id: superweapons
  effect: changed
credit:
- ZivDero
---

If a map ended while the shock wave of an [ion cannon](/systems/superweapons/#ion-cannon) was still spreading, it continued at the same place on the next map, or in a saved game that was loaded in the meantime. There it stopped the infantry and vehicles that it passed. Now it ends with the map.
