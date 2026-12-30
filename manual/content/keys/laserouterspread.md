---
key: LaserOuterSpread
summary: How much the color of the two lines beside a laser beam changes at random in each frame.
section: firing-geometry#laser-glow
see_also: ["IsLaser", "LaserOuterColor", "LaserInnerColor"]
when_omitted:
  kind: value
  value: "0,0,0"
---

Each number is the most that the red, green or blue of [`LaserOuterColor`](/keys/laseroutercolor/) goes up or down.

A number has no effect if the same number in `LaserOuterColor` is `0`, except at the lowest [detail level](/keys/detaillevel/#scope-client-settings). With `LaserOuterColor=0,0,0`, there are no lines at all.
