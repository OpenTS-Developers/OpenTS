---
key: MaxZVel
summary: Highest speed at which voxel debris is thrown up, in leptons per frame. The actual speed is random.
section: debris#flight
see_also: ["MinZVel", "MaxXYVel", "IsMeteor"]
when_omitted:
  kind: value
  value: "5"
---

:::danger
If this is lower than [`MinZVel`](/keys/minzvel/#scope-voxelanimtype), the game can crash when the debris is thrown. Set both, or the default of `5` may be too low.
:::

It has no effect on [meteors](/keys/ismeteor/#scope-voxelanimtype), which only use `MinZVel`.
