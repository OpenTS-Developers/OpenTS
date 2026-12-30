---
key: VoxelBarrelOffsetToBarrelEnd
summary: Position from which a building with a voxel barrel fires, in leptons.
section: building-turrets#voxel-barrels
see_also: ["BarrelAnimIsVoxel", "VoxelBarrelScale", "VoxelBarrelOffsetToPitchPivotPoint", "PrimaryFireFLH", "Burst"]
when_omitted:
  kind: value
  value: "0,0,0"
---

With `0,0,0`, the shots start at the origin of the barrel model instead of its end.

If the weapon has a [`Burst`](/keys/burst/) above `1`, the first shot starts at `Y`, the second at the same distance on the other side, and any others in the middle. For two barrels, set `Y` to half the distance between them.

[`PrimaryFirePixelOffset`](/keys/primaryfirepixeloffset/) replaces this position.
