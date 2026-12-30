---
key: ZShapePointMove
summary: Moves the invisible shape that determines which parts of the building are in front of a unit next to it, in pixels.
section: building-animations#lighting-and-depth
see_also: ["NormalZAdjust", "Foundation"]
when_omitted:
  kind: value
  value: "0,0"
---

Positive numbers move the shape to the left and up, and negative ones to the right and down.

It has no effect on [gates](/systems/walls-and-gates/#gates) while they are open or moving.
