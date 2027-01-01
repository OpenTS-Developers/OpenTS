---
key: Charges
summary: Makes a building charge before it can fire the weapon.
section: weapons#charging-weapons
see_also: ["TurretAnim", "TurretChargeAnimRate", "TurretAnimIsExclusive", "IsLaser"]
when_omitted:
  kind: value
  value: "no"
---

It only works if the weapon is the `Primary` of a building. While the building isn't charged, it can't fire its `Secondary` either.

The building loses its charge when it loses its target or is switched off, and normally also when there isn't enough power. A laser with a [`Burst`](/keys/burst/) has to charge again for each shot of the burst. If the building has more than one round of [`Ammo`](/keys/ammo/), a laser only loses its charge after the last one.

The [`TurretAnim`](/keys/turretanim/) of the building determines [how long it charges](/systems/weapons/#charging-weapons).
