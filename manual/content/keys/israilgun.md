---
key: IsRailgun
summary: Makes the weapon fire a beam that damages units and buildings on its way to the target.
section: firing-geometry#railguns
see_also: ["AmbientDamage", "AttachedParticleSystem", "ROF", "Warhead"]
when_omitted:
  kind: value
  value: "no"
---

The beam never damages walls. To destroy them, the weapon needs a [`Damage`](/keys/damage/#scope-weapontype) above `0` and a warhead that [damages walls](/systems/warheads/#walls-and-trees).

If a base defense ([`IsBaseDefense=yes`](/keys/isbasedefense/)) has a primary weapon with `Damage=0`, the AI doesn't build it when it adds defenses to its base.
