---
key: ShareSource
summary: The unit or building whose voxel model this debris uses instead of its own file.
section: debris#model
see_also: ["ShareBodyData", "ShareTurretData", "ShareBarrelData", "VoxelIndex"]
when_omitted:
  kind: value
  value: none
---

:::danger
If a map or another later file has the section of the unit or of the debris, repeat `ShareSource` and the `ShareBodyData`, `ShareTurretData` or `ShareBarrelData` line there in the section of the debris. Otherwise the game can crash or draw garbage.
:::

This can't happen if you set the file as [`Image`](/keys/image/#scope-aircrafttype) and remove these lines. Do that in the file that has them, not in a later one.

`ShareSource` has no effect if none of the three settings is `yes`. If the unit has no such model, the debris is invisible. Units with SHP artwork have no voxel body, and vehicles without a turret normally have no barrel either. Invisible debris still does its damage.
