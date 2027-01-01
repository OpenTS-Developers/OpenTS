---
key: MaxAngularVelocity
summary: Highest turning speed of voxel debris, in degrees per frame. Set it to the same value as MinAngularVelocity.
section: debris#flight
see_also: ["MinAngularVelocity", "Duration"]
when_omitted:
  kind: value
  value: "-1"
---

:::danger
If this is lower than [`MinAngularVelocity`](/keys/minangularvelocity/), the game can crash when the debris appears. Always set both, because the default of `-1` is normally too low.
:::

Debris only turns faster than `MinAngularVelocity` if this setting is more than 57 degrees higher, which is too fast to look right.
