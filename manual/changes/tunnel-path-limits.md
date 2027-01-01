---
title: Fix crashes in tunnels with a long, empty or broken path
category: fix
release: 0.3.0
targets:
- type: system
  id: movement-and-terrain
  effect: changed
credit:
- ZivDero
---

A path in [`[Tubes]`](/formats/scenario-terrain/#tunnels) can now have any number of steps. With 100 or more, only the first 100 were used and the end was lost, so units in the tunnel could get into the wrong cells or crash the game.

A line without a path, or with a direction in it that isn't `0` to `7` (or the `-1` at the end), is now skipped, and units can't enter the tunnel. Without a path, the game crashed when the first unit entered. Tunnel entrances without a line in `[Tubes]`, which random maps can have, can't be entered either.
