---
key: RadarEventSpeed
summary: How fast the rectangle of a radar event closes in, in radar pixels per redraw of the screen.
section: radar#rectangle
see_also: [RadarEventMinRadius, RadarEventRotationSpeed]
when_omitted:
  kind: value
  value: "1"
---

With `0`, the rectangle doesn't close in and the event never ends. It can then also prevent new events of the same type nearby.
