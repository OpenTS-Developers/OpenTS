---
key: WalkRate
summary: How long an SHP vehicle shows each frame of its walking animation, in game frames.
section: unit-artwork#shp-vehicles
when_omitted:
  kind: value
  value: "1"
---

It also applies to a voxel vehicle with several frames in its `.HVA`, but each one is shown for twice as long. It doesn't change the animations of infantry and aircraft.

:::danger
Don't use `0` on any unit, or the game crashes as soon as it moves. This includes infantry and aircraft.
:::
