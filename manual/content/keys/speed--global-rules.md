---
key: Speed
scope: global-rules
label: Jumpjets
summary: Top speed of all jumpjets in the air, in leptons per frame.
section: locomotors#flight
see_also: [Acceleration, TurnRate]
when_omitted:
  kind: value
  value: "30"
---

Set it to `10` or more. Jumpjets slow down to 0.3 times this speed in the last cell, so with a very low value they never arrive at their destination.
