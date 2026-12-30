---
title: Allow clients to start skirmishes, missions and multiplayer matches with spawn.ini
category: feature
release: 0.2.0
targets:
- type: command
  id: launch:spawn
  effect: added
- type: format
  id: spawn-ini
  effect: added
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, Rampastring, dkeeton, FunkyFr3sh, CCHyper, Belonit, hifi, Iran]
---

With the command line option [`-SPAWN`](/using/command-line/#spawn), the game starts what is in [`spawn.ini`](/formats/spawn-ini/): a skirmish, a campaign mission, or a multiplayer match through a CnCNet tunnel or a direct connection. It can also continue a saved game of any of these. The game skips the movies at the start and the menu, and closes when the match ends.

The people in the credits wrote the earlier spawners that this is based on.
