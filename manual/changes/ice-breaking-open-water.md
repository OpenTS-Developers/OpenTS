---
title: Stop open water breaking and swimming vehicles sinking through ice
category: fix
release: 0.3.0
targets:
- type: key
  id: IceBreakingWeight
  effect: changed
credit: [ZivDero]
---

A vehicle at or above `IceBreakingWeight=` broke the cells it entered even where they held no ice. It sank in open water and turned the water around it into ice edge pieces. A break now needs full or cracked ice in at least one cell of the block, so a heavy vehicle drives through open water unharmed.

The vehicle that broke the ice also sank whatever its movement zone, while every other vehicle on the broken cells stayed afloat when its `MovementZone` let it swim. The breaker now follows the same rule: a vehicle in the `Amphibious`, `AmphibiousCrusher`, `AmphibiousDestroyer`, `Water` or `WaterBeach` zone floats when the ice breaks under it.
