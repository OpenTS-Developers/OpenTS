---
key: Elasticity
scope: bullettype
label: Projectiles
summary: Share of its speed that a projectile with Bouncy has left after each bounce, such as 0.5 for half.
section: projectile-flight#bouncing-projectiles
see_also: [Bouncy, Arcing]
when_omitted:
  kind: value
  value: ".75"
---

With `0`, the projectile stops where it lands and explodes there. Above `1`, it gets faster with each bounce.
