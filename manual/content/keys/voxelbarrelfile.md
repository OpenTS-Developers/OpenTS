---
key: VoxelBarrelFile
summary: Voxel model of the barrel on an animated turret.
section: building-turrets#voxel-barrels
see_also: ["BarrelAnimIsVoxel", "TurretAnim", "VoxelBarrelScale", "TurretAnimIsVoxel"]
when_omitted:
  kind: value
  value: ""
---

For a [voxel turret](/systems/building-turrets/#voxel-turrets), the game finds the barrel by the name of the turret: it replaces `TUR` with `BARL`, so the barrel of `ART2TUR` is `ART2BARL.VXL`.

It can do the same for an animated turret if the name of its [`TurretAnim`](/keys/turretanim/) contains `TUR` after the 4th character. Then it ignores `VoxelBarrelFile`, and crashes if there is no model with `BARL`. So give the animation a name without `TUR`, such as `ART2GUN`.
