---
key: AttachedParticleSystem
summary: The particle system of a railgun, fire weapon or spark weapon.
section: [firing-geometry#railguns, firing-geometry#fire-weapons]
see_also: ["UseFireParticles", "UseSparkParticles", "IsRailgun"]
when_omitted:
  kind: value
  value: none
---

:::danger
Every weapon with [`IsRailgun=yes`](/keys/israilgun/), [`UseFireParticles=yes`](/keys/usefireparticles/) or [`UseSparkParticles=yes`](/keys/usesparkparticles/) needs a particle system, or the game crashes when it fires.
:::

It has no effect without one of these three settings. Set only one of them on a weapon, because each needs a different [`BehavesLike`](/keys/behaveslike/#scope-particlesystemtype) on the system: `Railgun`, `Fire` or `Spark`. With a wrong `BehavesLike`, or if the name of the system is misspelled, the weapon may fire only once.

The name can have up to 19 characters.
