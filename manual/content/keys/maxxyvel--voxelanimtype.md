---
key: MaxXYVel
scope: voxelanimtype
label: Voxel animations
summary: Highest sideways speed along each map axis, in leptons per frame. The actual speed is random.
section: debris#flight
see_also: ["MinZVel", "MaxZVel", "IsMeteor"]
when_omitted:
  kind: value
  value: "15"
---

:::danger
Set it to at least `0.5`, even for debris that should go straight up. With `0`, the game crashes when the debris appears.
:::
