---
title: Fix passengers leaving a transport toward a different cell than in Tiberian Sun
category: fix
release: 0.3.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

When the rear of a vehicle pointed almost exactly between two cells (within about 1.4 degrees), its passengers first tried to exit into the wrong cell. This mistake had been in OpenTS since 0.1.0. Now they start with the same cell as in Tiberian Sun.

Network games and recordings can go out of sync between builds with and without this fix.
