---
key: Warhead
scope: animtype
label: Animations
summary: The warhead for the damage that debris or a meteor does when it lands.
section: debris#impact
see_also: ["Damage", "DamageRadius", "ExpireAnim"]
when_omitted:
  kind: value
  value: none
---

Other animations ignore this warhead, even if they have a [`Damage`](/keys/damage/#scope-animtype). They use the one in [`FlameDamage2`](/keys/flamedamage2/), except for the animation `INVISO`, which uses [`C4Warhead`](/keys/c4warhead/).
