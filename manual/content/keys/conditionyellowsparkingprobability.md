---
key: ConditionYellowSparkingProbability
summary: The chance per frame that a unit or building with yellow health starts to spark, from 0 to 1.
section: destruction-and-debris#smoke-and-sparks
see_also: [ConditionRedSparkingProbability, ConditionYellow, DamageParticleSystems]
when_omitted:
  kind: value
  value: ".01"
---

With `.01`, new sparks start on average 100 frames after the last ones have ended. `0` turns them off.

If [`ConditionYellow`](/keys/conditionyellow/) and [`ConditionRed`](/keys/conditionred/) have the same value, only [`ConditionRedSparkingProbability`](/keys/conditionredsparkingprobability/) is used.
