---
key: Warhead
scope: animtype
label: Animations
summary: The warhead for the damage of the animation.
section: [animations#damage, debris#impact]
see_also: ["Damage", "DamageRadius", "ExpireAnim"]
when_omitted:
  kind: value
  value: none
---

Without it, an animation that does [`Damage`](/keys/damage/#scope-animtype) while it plays uses the warhead in [`FlameDamage2`](/keys/flamedamage2/). Debris and meteors do no damage without it.

The animation `INVISO` always uses [`C4Warhead`](/keys/c4warhead/).
