---
key: Speed
scope: weapontype
label: Weapons
summary: "Top speed of the weapon's homing projectile, from 0 to 100. Other projectiles get their speed from the weapon's Range."
section: weapons#projectile-speed
when_omitted:
  kind: value
  value: "0"
---

`100` is the maximum, about one cell per frame. A homing projectile normally starts slowly and accelerates. See [`Acceleration`](/keys/acceleration/#scope-bullettype).

Set a `Speed` for every homing projectile that isn't [`Inviso=yes`](/keys/inviso/). With `0`, the default, it starts in the wrong direction.
