---
key: StartColor1
summary: One end of the range from which a spark or a particle of a railgun trail gets its first color.
section: particle-systems#colors
see_also: ["StartColor2", "ColorList", "ColorSpeed"]
when_omitted:
  kind: value
  value: 0,0,0
---

Set [`StartColor2`](/keys/startcolor2/) too, or the range goes from this color to black. If both are `0,0,0`, all particles start with the first color in [`ColorList`](/keys/colorlist/).
