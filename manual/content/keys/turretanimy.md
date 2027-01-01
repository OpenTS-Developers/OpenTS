---
key: TurretAnimY
summary: Vertical position of the turret, in pixels.
section: building-turrets#animated-turrets
see_also: ["TurretAnimX", "TurretAnim", "TurretAnimIsVoxel", "TurretAnimYSort", "TurretAnimZAdjust"]
when_omitted:
  kind: value
  value: "0"
---

A negative value moves it up. The building also aims from this position.

With [`TurretAnimIsVoxel=yes`](/keys/turretanimisvoxel/) or [`BarrelAnimIsVoxel=yes`](/keys/barrelanimisvoxel/), it also moves the point where the shots start, unless [`PrimaryFirePixelOffset`](/keys/primaryfirepixeloffset/) is set.
