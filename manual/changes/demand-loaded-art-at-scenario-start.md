---
title: Fix network games going out of sync because of animations with DemandLoad=yes
category: fix
release: 0.3.0
targets:
- type: key
  id: DemandLoad
  scope: animtype
  effect: changed
- type: key
  id: DemandLoad
  scope: buildingtype
  effect: changed
- type: key
  id: DemandLoad
  scope: overlaytype
  effect: changed
- type: key
  id: DemandLoadBuildup
  effect: changed
- type: key
  id: FreeAfterPlaying
  effect: removed
- type: key
  id: FreeBuildup
  effect: removed
credit:
- ZivDero
---

Artwork with [`DemandLoad=yes`](/keys/demandload/) or [`DemandLoadBuildup=yes`](/keys/demandloadbuildup/) is now loaded when a map starts or a saved game is loaded. Before, it was loaded when the game first needed it, which could be at a different time for each player. The number of frames of an animation without `End` or `LoopEnd`, and the frame at which it made a crater, scorch mark or fire, could then differ between the players, and the game went out of sync.

`FreeAfterPlaying` on animations and `FreeBuildup` on buildings in `art.ini` no longer have an effect. They removed the artwork from memory after it was used. Now it stays loaded until the next map or saved game is loaded.
