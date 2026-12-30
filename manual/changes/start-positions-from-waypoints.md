---
title: Fix players starting on open ground while starting positions are still free
category: fix
release: 0.2.0
targets:
- type: system
  id: starting-forces
  effect: changed
- type: key
  id: Official
  scope: scenarios-2
  effect: changed
credit:
- ZivDero
---

Players now only start at a random place on open ground when all [starting positions](/systems/starting-forces/#starting-positions) that can be used, from the waypoints `0` to `7`, are taken. Before, on a map without `Official=yes`, somebody could get a random place while a position was still free.

[`Official`](/keys/official/#scope-scenarios) in `[Basic]` determines which waypoints can be used, as before.
