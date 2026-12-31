---
key: Bouncer
summary: Throws the animation up in an arc, so that it can be used as debris.
section: debris#debris-animations
see_also: ["IsMeteor", "MaxXYVel", "MinZVel", "Elasticity", "ExpireAnim", "Spawns"]
when_omitted:
  kind: value
  value: "no"
---

This works wherever the animation is used, except as the [`Next`](/keys/next/) of another animation. In the [`Explosion`](/keys/explosion/) of a unit or the [`AnimList`](/keys/animlist/) of a warhead, for example, it flies off from the place of the explosion.

The game draws the shadow automatically, so the SHP needs no shadow frames.
