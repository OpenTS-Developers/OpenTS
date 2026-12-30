---
key: Accelerates
summary: Makes a vehicle with the drive locomotor speed up gradually and brake before its destination.
section: movement-and-terrain#speeding-up-and-braking
see_also: ["AccelerationFactor", "DeaccelerationFactor", "SlowdownDistance"]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, the vehicle immediately drives as fast as the terrain allows and stops without braking. `AccelerationFactor`, `DeaccelerationFactor` and `SlowdownDistance` then have no effect.
