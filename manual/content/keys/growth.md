---
key: Growth
summary: How often this Tiberium grows, in frames.
section: tiberium#growing-and-spreading
see_also: [GrowthPercentage, TiberiumGrows]
when_omitted:
  kind: value
  value: "0"
  note: Grows as fast as possible.
---

To stop a type from growing, set [`GrowthPercentage=0`](/keys/growthpercentage/). With `Growth=0`, it grows in every frame.

In multiplayer, and in missions with [`TiberiumGrows=yes`](/keys/tiberiumgrows/#scope-scenarios), the delay is only 30% of this value.
