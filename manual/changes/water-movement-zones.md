---
title: Add the Water and WaterBeach movement zones
category: feature
release: 0.3.0
targets:
- type: enum
  id: MZoneType
  effect: changed
- type: system
  id: movement-and-terrain
  effect: changed
credit:
- ZivDero
---

[`MovementZone=`](/keys/movementzone/) accepts two new values for watercraft. `Water` limits a type to water cells, and `WaterBeach` limits it to water and beach cells.
