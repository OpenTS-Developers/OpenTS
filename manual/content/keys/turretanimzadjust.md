---
key: TurretAnimZAdjust
summary: Moves the turret closer to the viewer or farther away, so that it is drawn above or behind the building.
section: building-turrets#animated-turrets
see_also: ["TurretAnimYSort", "TurretAnim", "TurretAnimIsVoxel", "BarrelAnimIsVoxel"]
when_omitted:
  kind: value
  value: "0"
---

If parts of the turret are hidden by the building, set a lower value. Values outside of `-128` to `127` wrap around: `-200` works like `56` and moves the turret behind the building.

With [`BarrelAnimIsVoxel=yes`](/keys/barrelanimisvoxel/), only the turret moves. The voxel barrel stays in place.
