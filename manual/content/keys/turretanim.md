---
key: TurretAnim
summary: Animation of the turret, or the name of its voxel model.
section: building-turrets#animated-turrets
see_also: ["TurretAnimDamaged", "TurretAnimIsVoxel", "BarrelAnimIsVoxel", "VoxelBarrelFile", "TurretAnimX", "Turret"]
when_omitted:
  kind: value
  value: ""
---

With [`TurretAnimIsVoxel=yes`](/keys/turretanimisvoxel/), this is the name of a [voxel model](/systems/building-turrets/#voxel-turrets) instead of an animation.

Don't set it or [`TurretAnimDamaged`](/keys/turretanimdamaged/) on the [`WallTower`](/keys/walltower/). When the tower is damaged or repaired, they would replace the turret of its upgrade.
