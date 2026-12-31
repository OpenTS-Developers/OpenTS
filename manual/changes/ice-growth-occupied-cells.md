---
title: Fix water freezing under ships and naval yards
category: fix
release: 0.3.0
targets:
- type: key
  id: IceGrowthRate
  effect: changed
credit: [ZivDero]
---

Ice could grow in cells with a ship or a building with `WaterBound=yes`. Now a cell [doesn't freeze](/keys/icegrowthrate/) while it contains such a building or a vehicle that can't enter ice. With the original `Float=0%` in `[Ice]`, that includes all ships.
