---
title: Allow all game options in map pictures
category: feature
release: 0.3.0
targets:
- type: format
  id: picture-ini
  effect: changed
credit: [ZivDero]
---

With `Seats=Listed`, a [map picture settings file](/formats/picture-ini/#players) can now contain all [game options](/formats/spawn-ini/#game-options) of `spawn.ini`, with the same defaults. Before, `Bases`, `Credits`, `Crates`, `UnitCount`, `AIPlayers`, `AIDifficulty`, `FogOfWar`, `TechLevel`, `Firestorm` and `Seed` were the only ones that worked.

Files without `MCVRedeploy` or `AutoSurrender` now use `yes` for them, not `no`. Without `BridgeDestroy`, bridges can be destroyed, whatever the rules say.
