---
key: WindDirection
summary: Direction in which smoke and gas drift, from 0 to 7.
section: particle-systems#wind
see_also: [WindEffect, BehavesLike]
when_omitted:
  kind: value
  value: "-1"
---

`0` is north, the upper right of the screen. The other numbers follow clockwise in steps of 45 degrees: `1` is right, `2` is lower right, and `7` is up.

The default of `-1` isn't a direction. If you don't set one, particles with a [`WindEffect`](/keys/windeffect/) drift in an unpredictable direction.

A map can set a different direction.
