---
key: RadarEventColorSpeed
summary: How fast the rectangle of a radar event changes between its two colors, as the part of the change that happens per redraw of the screen.
section: radar#rectangle
when_omitted:
  kind: value
  value: ".05"
---

With `0`, the rectangle has a single color, the brighter one. With `.05`, it changes from one color to the other in 20 redraws. A higher value also makes the pattern of the two colors along its lines finer.
