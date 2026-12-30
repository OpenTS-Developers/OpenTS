---
key: FirestormActiveAnim
summary: Animation on the ends, corners and junctions of an active firestorm wall.
section: laser-fences#animations
when_omitted:
  kind: value
  value: none
---

:::danger
Set this animation, or the game crashes when a firestorm wall is switched on.
:::

Set [`LoopCount=-1`](/keys/loopcount/) on the animation, so that it plays as long as the wall is active. It is removed when the wall goes off.

Its center is 12 pixels above the middle of the section.
