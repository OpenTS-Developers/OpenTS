---
key: AS
summary: Allows the projectile to be fired at submerged targets.
section: projectile-flight#projectile-targets
see_also: [AN, AG, AA, Underwater]
when_omitted:
  kind: value
  value: "no"
---

To hit submarines that have uncloaked, the projectile also needs [`AN=yes`](/keys/an/).

A cloaked unit still has to be in [sensor coverage](/systems/cloaking/#sensor-coverage) before anyone can fire at it. If a submarine cloaks while a homing projectile is on its way to it, the projectile only follows it with `AS=yes`.
