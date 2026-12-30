---
title: Fix debris bouncing off cliffs in unpredictable directions
category: fix
release: 0.3.0
targets:
- type: system
  id: destruction-and-debris
  effect: changed
credit:
- ZivDero
---

From version 0.1.0 on, [debris](/systems/debris/) and other bouncing animations flew in an unpredictable direction after they hit a cliff to the north, northeast, northwest or west of them. Now they bounce off as in Tiberian Sun.
