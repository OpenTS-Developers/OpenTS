---
title: Harvesters now choose the nearest free refinery, or wait at a busy one if that is faster
category: feature
release: 0.2.0
targets:
- type: key
  id: Dock
  effect: changed
- type: system
  id: tiberium
  effect: changed
credit: [ZivDero, Rampastring]
---

A harvester used to drive to a free refinery of the first type in its [`Dock`](/keys/dock/) list for which one was available, even if a refinery of another type was closer. Now the order of the list only matters if two are equally far away.

It waits at a busy refinery if driving there and waiting takes less time than driving to a free one. The game estimates the waiting time from how much Tiberium the harvesters there still have to unload and how far the next one still has to drive. So it depends on the [`Storage`](/keys/storage/) and [`Speed`](/keys/speed/) of the harvesters and on [`HarvesterDumpRate`](/keys/harvesterdumprate/).
