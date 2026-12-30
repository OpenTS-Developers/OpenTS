---
key: VoxelBarrelScale
summary: Size of the voxel barrel, as a multiple of the size of its model.
section: building-turrets#voxel-barrels
see_also: ["BarrelAnimIsVoxel", "VoxelBarrelFile", "VoxelBarrelOffsetToBarrelEnd"]
when_omitted:
  kind: value
  value: "1.0"
---

[`VoxelBarrelOffsetToBarrelEnd`](/keys/voxelbarreloffsettobarrelend/) is multiplied by it too, so the shots still start at the end of the barrel. The other three offsets don't change.
