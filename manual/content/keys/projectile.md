---
key: Projectile
summary: The projectile that the weapon fires.
section: weapons#weapons
see_also: ["Warhead", "Speed", "ProjectileRange", "Range", "system:target-selection"]
when_omitted:
  kind: value
  value: none
---

By default, a projectile can be fired at targets on land and water. Set [`AA=yes`](/keys/aa/) on it for targets in the air, and [`AS=yes`](/keys/as/) for submerged ones. For an invisible projectile, set [`Inviso=yes`](/keys/inviso/).

:::danger
Every weapon that is fired needs a projectile, or the game crashes.
:::
