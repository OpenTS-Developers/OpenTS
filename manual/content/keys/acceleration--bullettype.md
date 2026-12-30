---
key: Acceleration
scope: bullettype
label: Projectiles
summary: How quickly a homing projectile speeds up, in leptons per frame gained each frame.
section: projectile-flight#homing-projectiles
see_also: [ROT, Speed]
when_omitted:
  kind: value
  value: "3"
---

The projectile normally starts at 1 lepton per frame. A `Speed` of `100` on the weapon is 255 leptons per frame, so with the default, it takes 85 frames to get that fast.

`Acceleration` only has an effect if the `Speed` of the weapon is at least `16`. If it is lower, the projectile gains 1 lepton per frame every second frame, and doesn't turn left or right until it has reached its top speed.

With `Acceleration=0` and a `Speed` of `16` or more, the projectile stays at 1 lepton per frame, so it hardly moves.
