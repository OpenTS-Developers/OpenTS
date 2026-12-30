---
key: AA
summary: Allows the projectile to be fired at targets that are in the air.
section: projectile-flight#projectile-targets
see_also: [AG, AN, AS]
when_omitted:
  kind: value
  value: "no"
---

A target is in the air when it is at least one height level above the ground. Hover vehicles never are.

With `AA=yes`, a unit can also fire at targets that are high above it but very close. See [`Range`](/keys/range/#scope-weapontype).
