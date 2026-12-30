---
key: NextParticle
summary: The particle that appears when this one disappears.
section: particle-systems#next-particle
see_also: ["NextParticleOffset", "Radius", "MaxEC", "BehavesLike"]
when_omitted:
  kind: value
  value: none
---

New smoke rises at the speed that the old particle had at the end, and its own [`Velocity`](/keys/velocity/) is ignored.

The new particle can have a `NextParticle` too. For smoke, use only a few steps, because the number of particles doubles with each of them.

:::danger
Smoke must not turn back into an earlier particle. The number of particles would double again and again until the game crashes.
:::

Gas can do that, but it then never disappears.
