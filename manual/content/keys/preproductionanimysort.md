---
key: PreProductionAnimYSort
summary: Changes the drawing order of the pre-production animation of a building among units and buildings, in leptons.
section: building-animations#production-animations
see_also: ["PreProductionAnim", "PreProductionAnimZAdjust"]
when_omitted:
  kind: value
  value: "0"
---

Even if you don't set it, its default replaces the [`YSortAdjust`](/keys/ysortadjust/) of the animation.

Values outside of `-128` to `127` wrap around: `200` works like `-56`.
