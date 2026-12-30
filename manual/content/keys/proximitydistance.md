---
key: ProximityDistance
summary: How close to its target or destination a levitating unit has to stop before it drifts the rest of the way, in cells.
section: locomotors#approach
see_also: ["IntentionalDriftVelocity", "IntentionalDeacceleration", "MaxVelocityWhenFollowing", "MaxVelocityWhenPissedOff"]
when_omitted:
  kind: value
  value: "1.5"
---

It is measured to the center of the target or destination. The unit stops half a cell from there, so with `0.5` or less it doesn't drift, and only arrives if it happens to stop within half a cell of it.
