---
key: IntentionalDeacceleration
summary: Speed that a levitating unit loses in each frame while it brakes for its target or destination, in leptons per frame.
section: locomotors#approach
see_also: ["Drag", "ProximityDistance", "MaxVelocityWhenFollowing", "MaxVelocityWhenPissedOff"]
when_omitted:
  kind: value
  value: "0.15"
---

With a higher value, it also waits less between two thrusts, because it has to stop before the next one. Set it above `0`, or the unit never stops and flies past its destination.
