---
key: UseFireParticles
summary: "Makes the weapon a flamethrower: the particles that it sprays do the damage."
section: firing-geometry#fire-weapons
see_also: ["AttachedParticleSystem", "UseSparkParticles", "ROF"]
when_omitted:
  kind: value
  value: "no"
---

The flames differ from other weapons:

- They damage allied units even with [`AffectsAllies=no`](/keys/affectsallies/) on the warhead of the particle.
- The unit gets no experience for what they destroy, and units hit by them don't retaliate.
- Difficulty, country, rank and firepower crates don't change their damage.
- They can't hit aircraft in the air.

They fly to where the target was when the weapon fired. On a vehicle with a turret, they normally don't follow a moving target. If the target is destroyed, the unit continues to spray for the rest of the `Lifetime`.

If the [`Damage`](/keys/damage/#scope-weapontype) of the weapon is less than `ROF` / 40, the AI doesn't build a base defense ([`IsBaseDefense=yes`](/keys/isbasedefense/)) with this primary weapon when it adds defenses to its base.
