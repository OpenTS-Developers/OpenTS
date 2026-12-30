---
key: DamageToFirestormDamageCoefficient
summary: How much sooner an active firestorm wall goes off for each point of damage, in frames.
section: laser-fences#duration
see_also: [FirestormWall, ChargeToDrainRatio]
when_omitted:
  kind: value
  value: "0.1"
---

The full damage of the weapon counts: `Verses` and the distance from the explosion don't reduce it. Each section that is hit costs time separately, so one explosion next to the wall usually counts several times.
