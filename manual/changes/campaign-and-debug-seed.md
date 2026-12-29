---
title: Fix the seed being ignored for missions in spawn.ini and in the -SEED option
category: fix
release: 0.2.0
targets:
- type: format
  id: spawn-ini
  effect: changed
- type: command
  id: launch:seed
  effect: changed
credit: [ZivDero]
---

If a client starts a mission with a `Seed` other than `0` in `[Settings]` of [`spawn.ini`](/formats/spawn-ini/#game-options), the random results are now the same each time, as in a skirmish. Before, the game used a new seed at every start.

In the Debug build, [`-SEED<number>`](/using/command-line/#seed) now uses its number, up to 65535. Before, it read every number as `0`, so each start had a new seed.
