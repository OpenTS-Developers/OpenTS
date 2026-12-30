---
key: MaxVelocityWhenPissedOff
summary: Speed below which a levitating unit with a target brakes, so that it can start its next thrust, in leptons per frame.
section: locomotors#approach
see_also: ["MaxVelocityWhenFollowing", "MaxVelocityWhenHappy", "IntentionalDeacceleration", "ProximityDistance"]
when_omitted:
  kind: value
  value: "6.5"
---

This doesn't limit its speed. With a higher value, it coasts for a shorter time after each thrust.

Set it above `0`, or the unit stops on the way to its target and doesn't start again.
