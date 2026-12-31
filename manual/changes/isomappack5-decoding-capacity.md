---
title: Fix missing terrain on very detailed maps
category: fix
release: 0.1.0
targets:
- type: format
  id: scenario-terrain
  effect: changed
credit: [ZivDero]
---

`[IsoMapPack5]` in a map can now be larger than 512,000 bytes. Before, the game cut off the rest without a message, and a part of the terrain was missing. The new limit is high enough for [the largest map](/formats/scenario-terrain/#blocks).

If the section is larger than that, the map doesn't load, and the debug log says why.
