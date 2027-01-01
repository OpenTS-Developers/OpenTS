---
key: Particle
summary: Particle system of the explosion.
section: [warheads#explosion-animations, warheads#webs]
see_also: [Webby, WebRadius, BehavesLike, HoldsWhat]
when_omitted:
  kind: value
  value: none
---

The explosion releases the particle in [`HoldsWhat`](/keys/holdswhat/) of the particle system. If the system has [`BehavesLike=Gas`](/keys/behaveslike/#scope-particlesystemtype), it is always the particle in `HoldsWhat` of `[GasCloudSys]` instead, except in webs.

The weapon needs a `Damage` other than `0`, or no particle appears. For webs, it can be `0`.
