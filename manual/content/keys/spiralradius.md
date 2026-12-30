---
key: SpiralRadius
summary: Distance between the spiral of a railgun trail and the beam, in leptons.
section: particle-systems#railgun-trails
see_also: [BehavesLike, SpiralDeltaPerCoord, ParticlesPerCoord, PositionPerturbationCoefficient]
when_omitted:
  kind: value
  value: "25.0"
---

With `0`, the particles start on the beam. They still move away from it if they have a [`Velocity`](/keys/velocity/).
