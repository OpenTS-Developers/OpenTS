---
key: VeinholeGrowthRate
summary: Time between two growth steps of the veins around a veinhole monster, in frames.
section: veins#growth
see_also: ["VeinholeShrinkRate", "MaxVeinholeGrowth"]
when_omitted:
  kind: value
  value: "100"
---

The actual time is random, from this value up to 1.5 times as long.

With `0` or a negative number, the veins grow in every frame.
