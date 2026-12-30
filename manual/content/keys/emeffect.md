---
key: EMEffect
summary: Makes projectiles cause an EMP instead of doing damage.
section: emp-pulse#emp-weapons
when_omitted:
  kind: value
  value: "no"
---

The other effects of an explosion, such as [webs](/systems/warheads/#webs) and damage to walls, don't happen either.

This only works for projectiles. If a unit with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) or an animation uses the warhead for its explosion, it does normal damage.

Weapons with [`IsSonic=yes`](/keys/issonic/) or [`UseFireParticles=yes`](/keys/usefireparticles/) can't cause an EMP.
