---
key: MovementPerturbationCoefficient
summary: How much the particles in a railgun trail vary in their direction of movement.
section: particle-systems#irregular-trails
see_also: [BehavesLike, VelocityPerturbationCoefficient, PositionPerturbationCoefficient, SpiralRadius]
when_omitted:
  kind: value
  value: "0.0"
---

With `0`, all particles move straight away from the beam. With `1`, the directions vary a lot, but still lead away from the beam.

It is hardly visible if the particles don't move, so set a [`Velocity`](/keys/velocity/) or a [`VelocityPerturbationCoefficient`](/keys/velocityperturbationcoefficient/) too.
