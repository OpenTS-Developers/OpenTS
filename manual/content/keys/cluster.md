---
key: Cluster
summary: Number of explosions of the projectile, or number of new projectiles if it splits.
section: [projectile-flight#cluster-projectiles, projectile-flight#splitting]
see_also: [Splits, AirburstWeapon, RetargetAccuracy]
when_omitted:
  kind: value
  value: "1"
---

With `0` or a negative number, a projectile that doesn't split has no explosion and does no damage. One with [`Splits=yes`](/keys/splits/) still explodes itself, but no new projectiles appear.
