---
key: AccelerationFactor
summary: How quickly a vehicle speeds up, as the share of its full speed that it gains per frame.
section: movement-and-terrain#speeding-up-and-braking
see_also: ["Accelerates", "DeaccelerationFactor"]
when_omitted:
  kind: value
  value: ".03"
---

`1` divided by the value is about the number of frames until the vehicle is at full speed.

Set it above `0`, or the vehicle normally can't start to move.
