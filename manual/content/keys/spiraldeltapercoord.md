---
key: SpiralDeltaPerCoord
summary: How far the spiral of a railgun trail turns for each lepton of its length, in radians.
section: particle-systems#railgun-trails
see_also: [BehavesLike, SpiralRadius, ParticlesPerCoord, PositionPerturbationCoefficient]
when_omitted:
  kind: value
  value: ".025"
---

A full turn is 6.28 radians, so it is 6.28 / `SpiralDeltaPerCoord` leptons long. With the default of `.025`, that is about one cell. With `.05`, there are two turns per cell.

With `0`, the particles form a straight line next to the beam. A negative number turns the spiral the other way.
