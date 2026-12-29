---
title: Maps with damaged terrain data no longer load
category: fix
release: 0.2.0
targets:
- type: format
  id: scenario-terrain
  effect: changed
credit:
- gunnarbeutner
---

If `[IsoMapPack4]` or `[IsoMapPack5]` of a map is [damaged](/formats/scenario-terrain/#damaged-terrain), the map now doesn't load. A message says that its data is damaged, and the [debug log](/using/debug-logging/) names the section. Before, the map started without the terrain of all cells after the damage.

A section is damaged if a block doesn't have the size from its header after decompression, or if the data ends inside the coordinates of a cell.
