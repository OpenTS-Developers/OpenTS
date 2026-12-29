---
key: Passive
summary: Makes a car of a train drive as fast as the engine.
section: movement-and-terrain#trains
see_also: ["IsTrain", "Accelerates", "MovementRestrictedTo"]
when_omitted:
  kind: value
  value: "no"
---

Don't set it on the engine or on other vehicles: without an engine that sets their speed, they normally don't move.

The car itself also needs [`Accelerates=yes`](/keys/accelerates/), the default. With `no`, it ignores the speed of the engine.
