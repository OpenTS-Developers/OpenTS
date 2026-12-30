---
key: ExpireAnim
scope: animtype
label: Animations
summary: The explosion that plays where this debris or meteor lands. Without it, there is no explosion damage.
section: debris#impact
see_also: ["Damage", "Warhead", "ExpireSound", "Bouncer"]
when_omitted:
  kind: value
  value: none
---

If this animation has a [`Damage`](/keys/damage/#scope-animtype) too, it is added to the `Damage` of the debris.

For a crater or a burn mark where the debris lands, set [`Crater=yes`](/keys/crater/#scope-animtype) or [`Scorch=yes`](/keys/scorch/) on this animation. On the debris itself, they don't mark that place.
