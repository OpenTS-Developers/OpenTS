---
key: Ranged
summary: Makes the projectile explode after it has flown a certain distance.
section: projectile-flight#flight-distance
see_also: [ProjectileRange, Range, Arm]
when_omitted:
  kind: value
  value: "no"
---

Set [`ProjectileRange`](/keys/projectilerange/) on the weapon too. Its default is about 390 cells, so without it, `Ranged=yes` has practically no effect.

For projectiles that another one [splits](/systems/projectile-flight/#splitting) into, set `Range` on their weapon instead.
