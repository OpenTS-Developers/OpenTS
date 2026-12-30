---
key: FirestormIdleAnim
summary: Animation that appears at random on the ends, corners and junctions of an active firestorm wall.
section: laser-fences#animations
when_omitted:
  kind: value
  value: none
---

:::danger
Set this animation, or the game crashes soon after a firestorm wall is switched on.
:::

Every 8 frames, each of these sections has a chance of 1 in 16 to play it, unless it is still playing. It is 50% translucent, and its center is about 69 pixels above the middle of the section.

Don't set [`LoopCount=-1`](/keys/loopcount/) on the animation. It isn't removed when the wall goes off, so it would stay there.
