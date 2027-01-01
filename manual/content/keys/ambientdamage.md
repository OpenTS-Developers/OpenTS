---
key: AmbientDamage
summary: Damage of a railgun beam or a sonic wave to everything on its way to the target.
section: [firing-geometry#railguns, firing-geometry#sonic-weapons]
see_also: ["IsSonic", "IsRailgun", "Damage", "system:walls-and-gates"]
when_omitted:
  kind: value
  value: "0"
---

The [`Verses`](/keys/verses/) of the warhead apply, but the damage is the same along the whole beam or wave.

**Railguns** do this damage once per shot. Difficulty, country, rank and firepower crates change it in the same way as [`Damage`](/keys/damage/#scope-weapontype).

**Sonic weapons** do it in each frame. Difficulty, country, rank and crates have no effect on it.

Other weapons do no damage with it.
