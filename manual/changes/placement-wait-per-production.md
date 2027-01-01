---
title: Fix the AI delaying a new unit after canceling a blocked one
category: fix
release: 0.3.0
targets:
- type: key
  id: PlacementDelay
  effect: changed
credit:
- ZivDero
---

If the AI cancels a unit or building that is finished but blocked, the next one from this factory no longer has to wait for the rest of the [`PlacementDelay`](/keys/placementdelay/). Ships, base defenses and everything in [`AISharedQueues`](/keys/aisharedqueues/) already worked like this.
