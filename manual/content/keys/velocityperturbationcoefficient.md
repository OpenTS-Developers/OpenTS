---
key: VelocityPerturbationCoefficient
summary: How much the speed of the particles in a railgun trail varies, in leptons per frame.
section: particle-systems#irregular-trails
see_also: [BehavesLike, MovementPerturbationCoefficient, PositionPerturbationCoefficient, Velocity]
when_omitted:
  kind: value
  value: "0.0"
---

Up to `.6`, the particles start up to about a third of this value faster or slower than their [`Velocity`](/keys/velocity/). With higher values, the difference grows quickly. If it is larger than the `Velocity`, some particles move toward the beam.

Particles are never slower than `Velocity` by more than [`MovementPerturbationCoefficient`](/keys/movementperturbationcoefficient/). If that is `0`, they can only be faster.
