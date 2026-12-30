---
title: Fix the map scrolling much too fast on fast computers
category: fix
release: 0.2.0
targets:
- type: key
  id: ScrollRate
  effect: changed
- type: key
  id: ScrollMethod
  effect: changed
- type: key
  id: ScrollMultiplier
  effect: changed
credit: [ZivDero, FunkyFr3sh]
---

Scrolling at the edge of the screen, and with the right mouse button if [`ScrollMethod`](/keys/scrollmethod/) is `0`, depended on the frame rate. With several hundred frames per second, the view shot across the map. Now the speed is the same on every computer, unless it is so slow that the game reacts to the mouse less than about 15 times per second. [`ScrollRate`](/keys/scrollrate/) and [`ScrollMultiplier`](/keys/scrollmultiplier/) work as before.

With a `ScrollMethod` other than `0`, `1` and `2`, dragging with the right mouse button moved the map by an unpredictable distance. Now it doesn't move the map.

FunkyFr3sh is credited for the limit on the scroll rate in ts-patches, which fixes the same problem in another way.
