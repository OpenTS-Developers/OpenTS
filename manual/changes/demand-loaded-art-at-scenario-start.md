---
title: Remove DemandLoad and fix network games going out of sync because of it
category: fix
release: 0.3.0
targets:
- type: key
  id: DemandLoad
  effect: removed
- type: key
  id: DemandLoadBuildup
  effect: removed
- type: key
  id: FreeAfterPlaying
  effect: removed
- type: key
  id: FreeBuildup
  effect: removed
- type: key
  id: Buildup
  effect: changed
- type: key
  id: Image
  scope: buildingtype
  effect: changed
credit:
- ZivDero
---

`DemandLoad`, `DemandLoadBuildup`, `FreeAfterPlaying` and `FreeBuildup` in `art.ini` no longer have an effect. All artwork can now be a [loose file or in any archive](/formats/mix/), and it stays in memory. You don't have to remove the settings from your files.

Artwork with `DemandLoad=yes` was loaded when the game first needed it, which could be at a different time for each player. Animations without `End` or `LoopEnd` could then differ between the players, and the game went out of sync.

If the file of such an animation is missing for a theater, the game now uses the `.SHP` with the name of the animation. Before, the animation was invisible.

The [`Buildup`](/keys/buildup/) of a building with `Theater=yes` no longer shows its shadows as images at the end, and [`BuildupTime`](/keys/builduptime/) works for it. [`Image`](/keys/image/#scope-buildingtype) in `art.ini` now works for it too.
