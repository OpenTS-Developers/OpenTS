---
title: Fix resumed multiplayer matches running at different speeds
category: fix
release: 0.3.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
---

In a match [resumed](/formats/spawn-ini/#multiplayer-saves) with `spawn.ini`, each computer used the `GameSpeed` of its own file. If the values were different, the match could go out of sync. Now it starts with the speed from the save. The first player in [color order](/formats/spawn-ini/#player-order) who isn't an observer then sets the `GameSpeed` of their file for everyone.
