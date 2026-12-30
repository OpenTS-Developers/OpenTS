---
key: VeinholeShrinkRate
summary: Time between two steps in which the veins of a destroyed veinhole monster disappear, in frames.
section: veins#destruction
see_also: ["VeinholeGrowthRate"]
when_omitted:
  kind: value
  value: "100"
---

The actual time is random, from this value up to 1.5 times as long. A few cells disappear in each step, so large fields take longer.

With `0` or a negative number, veins disappear in every frame.
