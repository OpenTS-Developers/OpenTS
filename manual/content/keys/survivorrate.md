---
key: SurvivorRate
summary: The share of a building's cost that determines how many infantry units get out when it is destroyed or sold.
section: destruction-and-debris#building-survivors
see_also: ["system:capture"]
when_omitted:
  kind: value
  value: ".5"
---

`0` doesn't turn survivors off, because the calculated number is always at least 1. Set [`SurvivorDivisor=0`](/keys/survivordivisor/) for that, or [`Crewed=no`](/keys/crewed/) on the building.

This value is the same for all sides. To change the number for one side, set its `SurvivorDivisor`.
