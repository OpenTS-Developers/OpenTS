---
key: Lobber
summary: Makes the weapon fire its arcing projectile in a high arc instead of a flat one.
section: projectile-flight#arcing-projectiles
see_also: ["Arcing", "Projectile", "Speed"]
when_omitted:
  kind: value
  value: "no"
---

Without `Lobber=yes`, the high arc is only used for targets that are close and very high up: the difference in height is greater than the horizontal distance.

The barrel is always raised to fit the primary weapon. If only the secondary weapon has `Lobber=yes`, its shots fly in a high arc, but the barrel usually points too low.
