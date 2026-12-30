---
title: Fix errors when the SHP of a Tiberium overlay has too few frames
category: fix
release: 0.1.0
targets:
- type: system
  id: tiberium
  effect: changed
credit: [ZivDero]
---

If the SHP file has no frame for the growth stage of a cell, the Tiberium and its shadow are now invisible in this cell. Before, the game read past the end of the list of frames.
