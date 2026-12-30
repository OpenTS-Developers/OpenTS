---
title: Allow buildings to not own the walls around them on a map
category: feature
release: 0.3.0
targets:
- type: key
  id: WallOwner
  scope: buildingtype
  effect: added
- type: system
  id: walls-and-gates
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- Rampastring
---

With [`WallOwner=no`](/keys/wallowner/#scope-buildingtype) on a building, the game ignores this building when it determines who owns the [walls that are already on the map](/systems/walls-and-gates/#walls-on-the-map), even if `WallOwner` of the country is `yes`. The other buildings of the country still count.

Rampastring wrote the Vinifera feature that this is based on.
