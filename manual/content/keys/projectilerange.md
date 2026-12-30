---
key: ProjectileRange
summary: How far the weapon's projectile can fly before it explodes, in cells.
section: projectile-flight#flight-distance
see_also: ["Ranged", "Projectile", "Range"]
when_omitted:
  kind: value
  value: "390.625"
---

Set it a few cells higher than [`Range`](/keys/range/#scope-weapontype). Turns and changes in height are part of the distance, so otherwise, the projectile can explode before it gets to its target. With `0`, it explodes immediately after the shot.

It only works if the projectile has [`Ranged=yes`](/keys/ranged/). Projectiles that another one [splits](/systems/projectile-flight/#splitting) into use the `Range` of their weapon instead.
