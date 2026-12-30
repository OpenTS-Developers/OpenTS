---
key: ChargeAnim
summary: Makes the turret animation of a building show how far its weapon has charged.
section: weapons#charging-animation
see_also: ["TurretAnim", "TurretChargeAnimRate", "TurretAnimIsExclusive", "Charges"]
when_omitted:
  kind: value
  value: "no"
---

With `no`, the `TurretAnim` of a building without a turret is hidden until the building charges for the first time, and then plays at its normal speed.

With `yes`, on a building with [`Turret=yes`](/keys/turret/), the frames show the charge instead of the direction of the turret.
