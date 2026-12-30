---
key: ActiveAnimThreeZAdjust
summary: Draws the third active animation of a building in front of it with a negative value, or behind it with a positive one.
section: building-animations#building-animations
see_also: ["ActiveAnimThree", "ActiveAnimThreeYSort"]
when_omitted:
  kind: value
  value: "0"
---

Values outside of `-128` to `127` wrap around: `-200` works like `56` and draws the animation behind the building.
