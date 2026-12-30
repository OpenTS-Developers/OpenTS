---
key: WalkFrames
summary: The number of frames in the walking animation of an SHP vehicle, for each facing.
section: unit-artwork#shp-vehicles
see_also: ["StartWalkFrame", "Facings", "StandingFrames", "WalkRate", "Turret"]
when_omitted:
  kind: value
  value: "12"
---

:::danger
Don't use `0`, or the game crashes when the vehicle moves. For a vehicle without a walking animation, such as a tank, set `WalkFrames=1`.
:::

Values above `127` don't work.
