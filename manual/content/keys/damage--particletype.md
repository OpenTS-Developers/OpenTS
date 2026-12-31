---
key: Damage
scope: particletype
label: Particles
summary: Damage that gas or a flame does each time it hits.
section: [particle-systems#gas, firing-geometry#flames]
when_omitted:
  kind: value
  value: "0"
---

Only particles with `BehavesLike=Gas` or `Fire` do damage. The [`Damage`](/keys/damage/#scope-weapontype) of the weapon isn't added to it.
