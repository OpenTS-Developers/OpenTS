---
key: MissileROTVar
summary: How much all homing projectiles weave on their way to the target.
section: projectile-flight#homing-projectiles
see_also: [ROT]
when_omitted:
  kind: value
  value: ".25"
---

How sharply they turn changes all the time, between their `ROT` and `ROT` × (1 + 2 × `MissileROTVar`).
