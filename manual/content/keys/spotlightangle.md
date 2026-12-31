---
key: SpotlightAngle
summary: Angle of the arc that a sweeping spotlight moves along, in radians.
section: lighting#beam-movement
see_also: [SpotlightSpeed, SpotlightAcceleration, HasSpotlight]
when_omitted:
  kind: value
  value: "20"
---

For a value in radians, multiply the degrees by `0.01745`: `.5` is about 29 degrees. The default of `20` is more than three full turns, so always set it.

The beam swings further than this angle, because it only starts to slow down at the ends of the arc. How much further depends on [`SpotlightSpeed`](/keys/spotlightspeed/) and [`SpotlightAcceleration`](/keys/spotlightacceleration/).
