---
key: ParticlesPerCoord
summary: Number of particles in a railgun trail for each lepton of its length.
section: particle-systems#railgun-trails
see_also: [BehavesLike, SpiralRadius, SpiralDeltaPerCoord, Laser, AttachedParticleSystem]
when_omitted:
  kind: value
  value: ".1"
---

A cell is 256 leptons long, so the default of `.1` makes about 25 particles per cell.

With `0`, the trail has no particles. Together with [`Laser=yes`](/keys/laser/), it is only a straight line.
