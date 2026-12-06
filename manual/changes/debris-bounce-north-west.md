---
title: Bounce debris off cliffs to the north and west
category: fix
release: 0.3.0
targets:
- type: system
  id: destruction-and-debris
  effect: changed
credit:
- ZivDero
---

Thrown wreckage and other bouncing animations now rebound correctly from a cliff that rises to the north, northeast, northwest or west of them. The rebound direction used to be read from memory outside the direction table, so it was unpredictable. Cliffs to the east, south, southeast and southwest behave as before. Builds on either side of this change compute different flights and desynchronize in a network game or replay.
