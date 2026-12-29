---
key: Radius
summary: For smoke, how far from the old particle the two new particles appear, in leptons.
section: particle-systems#next-particle
see_also: ["NextParticle", "NextParticleOffset"]
when_omitted:
  kind: value
  value: "0"
---

The distance is random, between an eighth and a quarter of this value along both axes of the map.

`Radius` isn't the size of the particle, and it has no effect on gas.

:::danger
With a [`NextParticle`](/keys/nextparticle/), smoke needs a `Radius` of `8` or more, or the game crashes when the first puff disappears.
:::
