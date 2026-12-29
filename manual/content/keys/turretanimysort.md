---
key: TurretAnimYSort
summary: Moves the turret forward or back in the order in which things on the ground are drawn, in leptons.
section: building-turrets#animated-turrets
see_also: ["TurretAnimY", "TurretAnimZAdjust", "TurretAnim", "TurretAnimIsVoxel"]
when_omitted:
  kind: value
  value: "0"
---

It only works if the animation has [`Surface=yes`](/keys/surface/). Otherwise, use [`TurretAnimZAdjust`](/keys/turretanimzadjust/).

Values outside of `-128` to `127` wrap around: `200` works like `-56`.

It has no effect on voxel turrets or on turrets with a voxel barrel.
