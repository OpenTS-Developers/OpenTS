---
key: AirburstWeapon
summary: Weapon that sets the type and damage of the new projectiles when the projectile splits.
section: projectile-flight#splitting
see_also: [Splits, Airburst, Cluster, RetargetAccuracy]
when_omitted:
  kind: value
  value: none
---

Only the settings `Projectile`, `Warhead`, `Damage`, `Range` and `Speed` of this weapon are used. The number of projectiles is set by [`Cluster`](/keys/cluster/), not by `Burst`. Damage bonuses of the unit that fires don't apply.

If the new projectiles have [`Ranged=yes`](/keys/ranged/), `Range` is how far they can fly.

`Speed` only has to be above `0`. Otherwise, homing projectiles fly to the side at first instead of down. Their top speed is always 50 leptons per frame.

:::danger
Every projectile that splits needs this weapon, and the weapon needs a `Projectile` and a `Warhead`. If no unit, building or superweapon uses the weapon, it also has to be listed in `[Weapons]`. Otherwise the game crashes.
:::
