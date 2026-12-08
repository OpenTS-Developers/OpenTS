---
title: Let a computer house build and place shipyards
category: feature
release: 0.3.0
targets:
- type: key
  id: AINavalYardAdjacency
  effect: added
- type: key
  id: AINavalYardMinimumWater
  effect: added
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero]
---

A computer house placed a `WaterBound=yes` structure with its ordinary placement search, which looks for land. It now searches for a site with water on one side, within `AINavalYardAdjacency=` cells of a structure it owns and opening onto at least `AINavalYardMinimumWater=` water cells, both under `[AI]`. When no site qualifies, the house builds the rest of its base and searches again after `PlacementDelay=`. A ship the house builds now waits on the water it is in, instead of being sent toward a cell on land.
