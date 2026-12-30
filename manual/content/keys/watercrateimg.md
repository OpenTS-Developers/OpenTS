---
key: WaterCrateImg
summary: Overlay of random crates on water.
section: crates#crates-on-water
see_also: [WoodCrateImg, WaterCrate]
when_omitted:
  kind: value
  value: none
---

Without it, crates that would appear on water are placed on land nearby.

With [`NoUseTileLandType=yes`](/keys/nousetilelandtype/), which is the default, the cell of the crate is no longer water but has the [`Land`](/keys/land/) of the overlay, normally `Clear`. Ships usually can't enter it then, even after the crate is gone. If you set `no`, leave out `Land`.

In missions, crates with this overlay give what [`WaterCrate`](/keys/watercrate/) sets.
