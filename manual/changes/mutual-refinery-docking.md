---
title: Fix harvesters blocking the refineries of players who aren't allied with them
category: fix
release: 0.1.0
targets:
- type: system
  id: tiberium
  effect: changed
- type: system
  id: veins
  effect: changed
credit: [ZivDero, dkeeton]
---

Harvesters and vein harvesters can now only enter another player's refinery, or building for veins, if both players are allied with each other. Before, a harvester could reserve or block it even if the alliance was only one-sided.

By themselves, harvesters still only choose their owner's buildings from their [`Dock`](/keys/dock/) list. Even if it is in this list, a building only accepts harvesters if it is a refinery, and vein harvesters if it is a building for veins.
