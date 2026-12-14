---
title: Stop ice growing under ships and naval structures
category: fix
release: 0.3.0
targets:
- type: key
  id: IceGrowthRate
  effect: changed
credit: [ZivDero]
---

Ice could grow over a cell holding a ship or part of a `WaterBound=yes` structure. A water cell now stays water while it holds a vehicle that cannot enter ice, such as a ship under the stock `[Ice] Float=0%`, or part of a `WaterBound=yes` structure.
