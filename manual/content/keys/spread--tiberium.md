---
key: Spread
scope: tiberium
label: Tiberium types
summary: How often this Tiberium spreads to new cells, in frames.
section: tiberium#growing-and-spreading
when_omitted:
  kind: value
  value: "0"
  note: Spreads as fast as possible.
---

To stop a type from spreading, set [`SpreadPercentage=0`](/keys/spreadpercentage/). With `Spread=0`, it spreads in every frame.

[`TiberiumGrows=yes`](/keys/tiberiumgrows/#scope-scenarios) doesn't change this delay.
