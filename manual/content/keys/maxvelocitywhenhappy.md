---
key: MaxVelocityWhenHappy
summary: Speed below which a wandering levitating unit can start its next thrust, in leptons per frame.
section: locomotors#wandering
see_also: ["AccelerationProbability", "MaxVelocityWhenFollowing", "MaxVelocityWhenPissedOff", "Drag"]
when_omitted:
  kind: value
  value: "4"
---

This doesn't limit its speed. If the unit is still moving, the new thrust is added to its movement, so with a high value it can get faster with each thrust.

With `0`, it always comes to a stop first.
