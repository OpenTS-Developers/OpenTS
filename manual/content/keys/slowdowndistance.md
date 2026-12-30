---
key: SlowdownDistance
summary: How far from its destination a vehicle or aircraft starts to slow down, in leptons.
section: movement-and-terrain#speeding-up-and-braking
see_also: ["Accelerates", "DeaccelerationFactor", "IsDropship"]
when_omitted:
  kind: value
  value: "500"
---

A cell has 256 leptons. The distance is measured in a straight line, not along the way that the vehicle takes.

A vehicle that starts within this distance of its destination doesn't get faster than 30% of its full speed, so a high value makes short trips slow. With `0`, vehicles don't brake before their destination.

[Aircraft](/systems/aircraft-operations/) also use this setting, regardless of [`Accelerates`](/keys/accelerates/). They normally get slower the closer they are to their destination. Always set it above `0` for them.
