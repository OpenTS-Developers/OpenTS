---
key: BarrelAnimIsVoxel
summary: Uses a voxel model for the barrel of an animated turret.
section: building-turrets#voxel-barrels
see_also: ["VoxelBarrelFile", "VoxelBarrelScale", "VoxelBarrelOffsetToBarrelEnd", "TurretAnimIsVoxel", "TurretAnim", "PrimaryFireFLH"]
when_omitted:
  kind: value
  value: "no"
---

Don't combine it with [`TurretAnimIsVoxel=yes`](/keys/turretanimisvoxel/). The building would then have a voxel turret, but its shots would start at [`VoxelBarrelOffsetToBarrelEnd`](/keys/voxelbarreloffsettobarrelend/).
