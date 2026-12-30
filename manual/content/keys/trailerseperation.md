---
key: TrailerSeperation
summary: Time between two pieces of the trail, in game frames.
section: animations#trails
see_also: ["TrailerAnim"]
when_omitted:
  kind: value
  value: "0"
---

:::danger
With the default of `0`, an animation with a [`TrailerAnim`](/keys/traileranim/#scope-animtype) crashes the game as soon as it appears. That also happens if you write `TrailerSeparation`, because the game doesn't know this name.
:::

An animation that plays for less time than this can end without leaving a trail.
