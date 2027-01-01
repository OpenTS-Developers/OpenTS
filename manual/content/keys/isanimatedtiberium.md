---
key: IsAnimatedTiberium
summary: Removes the animation when the overlay that started it is gone.
section: terrain#animated-overlays
see_also: ["CellAnim", "system:tiberium"]
when_omitted:
  kind: value
  value: "no"
---

Only use it on animations in the [`CellAnim`](/keys/cellanim/#scope-overlaytype) of an overlay. Other animations with this key normally disappear immediately.

The animation is also removed when another overlay with a different `CellAnim` replaces the first one.
