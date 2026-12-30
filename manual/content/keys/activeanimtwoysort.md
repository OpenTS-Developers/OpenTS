---
key: ActiveAnimTwoYSort
summary: Changes the drawing order of the second active animation of a building among units and buildings, in leptons.
section: building-animations#building-animations
see_also: ["ActiveAnimTwo", "ActiveAnimTwoZAdjust"]
when_omitted:
  kind: value
  value: "0"
---

It replaces the [`YSortAdjust`](/keys/ysortadjust/) of the animation, even if you don't set it.

Values outside of `-128` to `127` wrap around: `200` works like `-56`.
