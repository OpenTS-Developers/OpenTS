---
title: Allow mods to set how many pips a unit or building has
category: feature
release: 0.2.0
targets:
- type: key
  id: MaxPips
  effect: added
- type: key
  id: PipScale
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, Rampastring]
---

[`MaxPips`](/keys/maxpips/) sets the number of pips that a selected unit or building shows for its [`PipScale`](/keys/pipscale/). Without it, the number is the same as before. There are never more pips than the unit's `Ammo` or `Passengers`, or the storage of a building.
