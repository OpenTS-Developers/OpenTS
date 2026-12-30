---
key: AccelerationDuration
summary: How long a levitating unit accelerates with each thrust, in frames.
section: locomotors#thrust
see_also: ["Acceleration", "InitialBoost", "Drag", "AccelerationProbability"]
when_omitted:
  kind: value
  value: "20"
---

With `0`, a thrust consists only of the [`InitialBoost`](/keys/initialboost/). Don't use negative numbers, or the unit gets stuck after its first thrust.
