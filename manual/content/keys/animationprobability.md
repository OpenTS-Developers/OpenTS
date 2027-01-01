---
key: AnimationProbability
summary: Chance in each game frame that an animated Tiberium tree starts its animation.
section: tiberium#tiberium-trees
see_also: [IsAnimated, AnimationRate]
when_omitted:
  kind: value
  value: "0"
---

You can also write it as a percentage: `2%` is the same as `.02`. With `.02`, the animation starts after 50 game frames on average, counted from the end of the last one.

With `0`, it never starts. With `1`, there is no break between two animations.
