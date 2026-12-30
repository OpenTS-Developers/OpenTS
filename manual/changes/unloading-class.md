---
title: Allow each harvester type to look like a different vehicle while it unloads
category: feature
release: 0.2.0
targets:
- type: key
  id: UnloadingClass
  effect: added
- type: key
  id: UnloadingHarvester
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, CCHyper]
---

All Tiberium harvesters used to look like the vehicle in [`UnloadingHarvester`](/keys/unloadingharvester/) while they unloaded. [`UnloadingClass`](/keys/unloadingclass/) now sets another one for a single type. It also works for vein harvesters, which ignore `UnloadingHarvester`.
