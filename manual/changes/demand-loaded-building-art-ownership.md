---
title: Fix memory errors with DemandLoad and missing buildups with FreeBuildup
category: fix
release: 0.2.0
targets:
- type: key
  id: DemandLoad
  scope: buildingtype
  effect: changed
- type: key
  id: DemandLoad
  scope: animtype
  effect: changed
- type: key
  id: DemandLoad
  scope: overlaytype
  effect: changed
- type: key
  id: DemandLoadBuildup
  effect: changed
- type: key
  id: FreeBuildup
  effect: changed
credit: [Krisztiaan, ZivDero]
---

A building with [`DemandLoad=yes`](/keys/demandload/#scope-buildingtype) could corrupt the memory of the game when a theater was loaded, when its buildup was removed from memory, or when the game was closed. This is fixed, also for [animations](/keys/demandload/#scope-animtype) and [overlays](/keys/demandload/#scope-overlaytype) with `DemandLoad=yes`.

`FreeBuildup=yes` now only has an effect with [`DemandLoadBuildup=yes`](/keys/demandloadbuildup/). Before, it removed the buildup from memory for good if `DemandLoadBuildup=yes` was missing. Later buildings of this type then had no animation for being built or sold, couldn't be sold, and had no technicians among their survivors when they were destroyed.

An overlay with `DemandLoad=yes` that doesn't use different files for each theater now loads the `.SHP` file with the ID from its `Image`. Before, the game looked for a random file name.
