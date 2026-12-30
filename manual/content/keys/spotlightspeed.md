---
key: SpotlightSpeed
summary: Speed of a sweeping spotlight, in radians per frame.
section: lighting#beam-movement
see_also: [SpotlightAcceleration, SpotlightAngle, HasSpotlight]
when_omitted:
  kind: value
  value: ".05"
---

A spotlight that [circles](/reference/enums/spotlight-behavior/) around its building always moves at 4 times this speed. Use a positive value: with `0`, the beam only moves when it follows a unit.
