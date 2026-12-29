---
key: Arm
summary: How many frames pass before a homing projectile can explode at the place where its target was at the start.
section: projectile-flight#homing-projectiles
see_also: [ROT]
when_omitted:
  kind: value
  value: "0"
---

If the target moves while a homing projectile is on its way, the projectile can fly past the place where the target was at the start. If it passes within about 2 cells of this place, it normally explodes there. To avoid this, set `Arm` to more frames than the longest flight takes.

`Arm` delays nothing else: the projectile can still hit its target, the ground or a wall before that. Against aircraft, `Arm` is always `0`.
