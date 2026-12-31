---
title: Fix animations starting with the wrong frame after another animation
category: fix
release: 0.3.0
targets:
- type: key
  id: Next
  effect: changed
- type: key
  id: Start
  effect: changed
- type: key
  id: Reverse
  effect: changed
- type: key
  id: PingPong
  effect: changed
credit:
- ZivDero
---

If an animation with a [`Start`](/keys/start/) above `0` was the [`Next`](/keys/next/) of another one, it began too late. With [`Reverse=yes`](/keys/reverse/) on one of the two, the next one played in the wrong direction or stayed on the map as an invisible animation. Now it plays like any other animation.

An animation with [`PingPong=yes`](/keys/pingpong/), a `Start` above `0` and a `LoopCount` other than `0` or `1` disappeared after a while. Now it keeps playing.
