---
title: Fix veins not growing on maps with large vein fields
category: fix
release: 0.2.0
targets:
- type: system
  id: veins
  effect: changed
- type: key
  id: MaxVeinholeGrowth
  effect: changed
credit:
- ZivDero
---

A veinhole monster stops growing when it has more than [`MaxVeinholeGrowth`](/keys/maxveinholegrowth/) − 100 cells with fully grown veins. But fully grown veins that were already on the map counted twice, and thin veins counted too. So with the original rules, the monster grew no more veins if the map already gave it more than about 950 cells of fully grown ones.

Now each cell with fully grown veins counts once, and thin veins don't count. A cell where the veins couldn't become fully grown no longer counts either.
