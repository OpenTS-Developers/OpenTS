---
key: LaserOuterColor
summary: Color of the two lines beside a laser beam.
section: firing-geometry#laser-glow
see_also: ["IsLaser", "LaserInnerColor", "LaserOuterSpread"]
when_omitted:
  kind: value
  value: "0,0,0"
---

With `0,0,0`, there are no lines beside the beam.

If only some of the numbers are `0`, the lines show the red, green or blue of the ground below them instead. At the lowest [detail level](/keys/detaillevel/#scope-client-settings), they always have this color.
