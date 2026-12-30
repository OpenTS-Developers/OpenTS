---
key: TurretOffset
summary: Moves the turret and the firing positions of both weapons forward or back, in leptons.
section: weapons#firing-position
see_also: ["PrimaryFireFLH", "SecondaryFireFLH", "Turret", "Voxel"]
when_omitted:
  kind: value
  value: "0"
---

A negative value moves them back. Don't add it to the firing positions: the game already does that.

On vehicles, a large offset looks wrong when the turret is turned to the side, because the shots then no longer start at the barrel. An SHP turret doesn't move at all. Only the firing positions do.

On buildings, it moves the firing position of every turret, but only voxel turrets move on the screen. Move the picture of other turrets with [`TurretAnimX`](/keys/turretanimx/) and [`TurretAnimY`](/keys/turretanimy/).
