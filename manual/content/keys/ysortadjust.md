---
key: YSortAdjust
summary: Moves the animation forward or backward in the drawing order, in leptons.
section: animations#drawing-order
see_also: ["YDrawOffset", "Surface", "ActiveAnimYSort"]
when_omitted:
  kind: value
  value: "0"
---

One cell is 256 leptons. With a negative number, the animation is drawn behind more units and buildings.

It only works with [`Surface=yes`](/keys/surface/), or if the animation is attached to a unit or building, such as a fire on a damaged building. For an animation that is set on a building, a setting of the building replaces it, such as [`ActiveAnimYSort`](/keys/activeanimysort/). If the building doesn't have this setting, it counts as `0`.
