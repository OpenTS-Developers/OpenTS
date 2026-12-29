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

With `LaserOuterColor=0,0,0`, it has no effect. The second and third numbers only have an effect at the lowest [detail level](/keys/detaillevel/#scope-client-settings).
