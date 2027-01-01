---
key: LaserInnerColor
summary: Color of the line in the middle of a laser beam.
section: firing-geometry#lasers
see_also: ["IsLaser", "LaserOuterColor", "LaserOuterSpread", "LaserDuration"]
when_omitted:
  kind: value
  value: "0,0,0"
---

If one of the numbers is `0`, the beam shows the red, green or blue of the ground below it instead. So a beam with `255,0,0` is hard to see on snow. Use `255,1,1` for pure red.

At the lowest [detail level](/keys/detaillevel/#scope-client-settings), the line always has this color, and the default is black instead of invisible.
