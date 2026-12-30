---
key: ZFudgeCliff
summary: How far a unit is moved back in the drawing order while it is behind a cliff.
section: unit-artwork#drawing-order
see_also: ["ZFudgeBridge", "ZFudgeColumn", "ZFudgeTunnel"]
when_omitted:
  kind: value
  value: "10"
---

A unit is behind a cliff if the ground one or two cells below it on the screen is at least 4 levels higher. If only the first of these cells is that high, the value counts twice.
