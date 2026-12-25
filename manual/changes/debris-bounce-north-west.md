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

Thrown wreckage and other bouncing animations now rebound from a cliff that rises to the north, northeast, northwest or west of them the way Tiberian Sun does. Since 0.1.0, a mistake in the reconstructed source made the rebound direction from those cliffs unpredictable, and this fix corrects it. Cliffs to the east, south, southeast and southwest behave as before. Builds on either side of this change compute different flights and desynchronize in a network game or replay.
