---
key: ColorSpeed
summary: How fast a spark or a particle of a railgun trail changes its color.
section: particle-systems#colors
see_also: ["ColorList", "StartColor1", "StartColor2"]
when_omitted:
  kind: value
  value: "0"
---

Even with `0`, the colors change, because the game adds a small random number in each frame. The change from one color to the next takes about 1 / (`ColorSpeed` + 0.025) frames: 40 with `0`, and 8 with `.1`.
