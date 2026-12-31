---
title: Fix flamethrowers spraying in a straight line after loading a save
category: fix
release: 0.3.0
targets:
- type: system
  id: firing-geometry
  effect: changed
credit:
- EJ
---

If a save was loaded before any map had been played since the start of the game, [flames](/systems/firing-geometry/#fire-weapons) didn't move from side to side until somebody fired a laser or a sonic weapon. Now they always do.
