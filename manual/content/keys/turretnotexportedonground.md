---
key: TurretNotExportedOnGround
summary: Set it to yes if the barrel of a voxel turret is already at the right place in its model. Otherwise, the game moves it.
section: building-turrets#voxel-turrets
see_also: ["PrimaryFireFLH", "TurretAnimIsVoxel", "Voxel"]
when_omitted:
  kind: value
  value: "no"
---

To aim up or down, the game turns the barrel around a pivot. This setting changes where the barrel and the pivot are:

| | `no` | `yes` |
| --- | --- | --- |
| Barrel | Moved from its place in the model: forward by the first number of [`PrimaryFireFLH`](/keys/primaryfireflh/), and up by the third | At its place in the model |
| Pivot | The origin of the turret's model | The first and third numbers of `PrimaryFireFLH` |

`yes` is easier to set up. Make the barrel at the height where it sits on the turret, and set `PrimaryFireFLH` to the point where it is attached.

With `no`, the attached end of the barrel should be at the origin of its model. The barrel also moves backward when it is raised, because the pivot is below it.
