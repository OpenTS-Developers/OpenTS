---
key: CurleyShuffle
summary: Whether a hovering aircraft changes firing position between salvos.
when_omitted:
  kind: value
  value: "no"
---

While the target stays in range, `CurleyShuffle=no` lets the aircraft fire successive [salvos](/keys/salvo/) from the same position. If it needs to turn to face the target, it turns in place.

With `CurleyShuffle=yes`, the aircraft picks a new firing position before starting another salvo. If it needs to turn to fire, it ends the current salvo early.

If the target moves out of range, either setting ends the salvo. The aircraft picks a new firing position if it has another round left.

Strafing aircraft ignore `CurleyShuffle`. An aircraft type can also replace it with [`AttackController`](/keys/attackcontroller/): `Hover` acts as `no`, and `Shuffle` acts as `yes`. That page also says which aircraft strafe.
