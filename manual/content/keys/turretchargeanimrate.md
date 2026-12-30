---
key: TurretChargeAnimRate
summary: How long a building takes to charge its weapon.
section: weapons#charging-weapons
see_also: ["TurretAnim", "TurretAnimIsExclusive", "Charges", "ChargeAnim"]
when_omitted:
  kind: value
  value: "3"
---

With `0`, the building never finishes charging and never fires.

At yellow health or below, the charge time is calculated from [`TurretAnimDamaged`](/keys/turretanimdamaged/) instead, if it is set.
