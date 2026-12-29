---
key: RadarEventRotationSpeed
summary: How fast the rectangle of a radar event turns while it closes in, in radians per redraw of the screen.
section: radar#rectangle
see_also: [RadarEventSpeed, RadarEventMinRadius]
when_omitted:
  kind: value
  value: ".1"
---

One degree is about `.017`. The rotation can't be turned off: with `0`, the event never ends and can prevent new ones of the same type nearby.

The rectangle stops when it is about upright. With a high value, it can stay tilted. With a very low value such as `.001`, it can go on turning for a long time after it has closed in.
