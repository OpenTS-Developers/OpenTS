---
key: SAM
summary: Makes a building attack only aircraft in the air, with both weapons at the same time.
section: target-selection#air-defenses
see_also: [AA, Powered, "system:power"]
when_omitted:
  kind: value
  value: "no"
---

Its primary weapon needs a projectile with [`AA=yes`](/keys/aa/), or the building never fires. This weapon also sets the range for both. The secondary weapon is only fired if its projectile has `AA=yes` too, and the time until the next shot is then the [`ROF`](/keys/rof/) of the secondary weapon.

Set [`Turret=no`](/keys/turret/). With a turret, the building can stop turning before it faces its target, and then doesn't fire.
