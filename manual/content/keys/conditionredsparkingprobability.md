---
key: ConditionRedSparkingProbability
summary: The chance per frame that a unit or building with red health starts to spark, from 0 to 1.
section: destruction-and-debris#smoke-and-sparks
see_also: [ConditionYellowSparkingProbability, ConditionRed, DamageParticleSystems]
when_omitted:
  kind: value
  value: ".02"
---

With `.02`, new sparks start on average 50 frames after the last ones have ended. `0` turns them off.
