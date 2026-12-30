---
key: MaxVelocityWhenFollowing
summary: Speed below which a levitating unit on the way to a destination brakes, so that it can start its next thrust, in leptons per frame.
section: locomotors#approach
see_also: ["MaxVelocityWhenPissedOff", "MaxVelocityWhenHappy", "IntentionalDeacceleration", "ProximityDistance"]
when_omitted:
  kind: value
  value: "5"
---

This doesn't limit its speed. With a higher value, it coasts for a shorter time after each thrust.

Set it above `0`, or the unit stops on the way and doesn't start again.
