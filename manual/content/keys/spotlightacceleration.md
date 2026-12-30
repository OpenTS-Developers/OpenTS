---
key: SpotlightAcceleration
summary: How quickly a sweeping spotlight speeds up and slows down, in radians per frame, per frame.
section: lighting#beam-movement
see_also: [SpotlightSpeed, SpotlightAngle, HasSpotlight]
when_omitted:
  kind: value
  value: ".005"
---

With `0`, the beam doesn't sweep.

The beam only starts to slow down when it is half of [`SpotlightAngle`](/keys/spotlightangle/) away from the middle. The lower the value, the longer it needs to turn back, and the farther it swings beyond that.
