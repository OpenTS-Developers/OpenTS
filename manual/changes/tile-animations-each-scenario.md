---
title: Fix wrong tile animations when the next map uses the same theater
category: fix
release: 0.3.0
targets:
- type: format
  id: theater-control
  effect: changed
credit:
- ZivDero
---

This happened if a setting such as [`Tile01Anim`](/formats/theater-control/#tile-animations) had an animation that isn't in `[Animations]` of the rules. The next map in the same theater could then show another animation on the tile, or use one that no longer existed. Now each map uses the animation that is set. The original files list all tile animations and weren't affected.
