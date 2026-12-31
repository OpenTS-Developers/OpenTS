---
key: ROT
scope: bullettype
label: Projectiles
summary: Makes the projectile home in on its target if above 0. Higher numbers let it turn more sharply.
section: projectile-flight#homing-projectiles
when_omitted:
  kind: value
  value: "0"
---

The value is how far the projectile can turn in each game frame, in 1/256 of a full turn. If it flies in circles around its target, set a higher `ROT`, or a lower `Speed` on the weapon.

With `1`, it normally flies straight at its target instead of following the ground, so hills can stop it.
