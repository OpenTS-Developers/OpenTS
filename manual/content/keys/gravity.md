---
key: Gravity
summary: How fast arcing projectiles fly and fall.
section: projectile-flight#gravity
see_also: [Arcing, Floater, HoverHeight, HoverDampen, Elasticity]
when_omitted:
  kind: value
  value: "3"
---

Don't set it in a map: the speed of the projectiles is still calculated with the value from the rules files. With a higher value in the map, arcing weapons can no longer fire at far targets. With a lower one, they can fire farther than their `Range`.

With `0` or a negative number, projectiles with [`ROT=0`](/keys/rot/#scope-bullettype) don't get to their targets anymore.

`Gravity` also pulls down hovering and levitating vehicles and sparks. Gas flows down slopes faster with a higher value. It has no effect on debris or animations.
