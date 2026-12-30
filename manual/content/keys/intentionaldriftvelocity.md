---
key: IntentionalDriftVelocity
summary: Speed of a levitating unit on the last part of the way to its target or destination, in leptons per frame.
section: locomotors#approach
see_also: ["ProximityDistance", "MaxBlockCount", "Acceleration", "InitialBoost"]
when_omitted:
  kind: value
  value: "0.3"
---

Always set it to `1.5` or more. With a lower value, the unit can't move in every direction, and below `1`, as with the default, it doesn't move and never arrives.

A unit that is blocked also moves back to the center of its cell at this speed.
