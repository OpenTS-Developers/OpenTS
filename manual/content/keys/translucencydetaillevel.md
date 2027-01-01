---
key: TranslucencyDetailLevel
summary: Lowest detail setting at which the animation is translucent, from 0 (low) to 2 (high). Below it, the animation is solid.
section: animations#translucency
see_also: ["Translucency", "Translucent", "DetailLevel"]
when_omitted:
  kind: value
  value: "0"
---

For an animation of a building that can cloak, set [`DetailLevel`](/keys/detaillevel/#scope-animtype) to the same value. Otherwise, players with a lower detail setting still see the animation when the building is cloaked.
