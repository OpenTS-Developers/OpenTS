---
title: Fix pathfinding crashes on large maps, on very long routes and near the map edge
category: fix
release: 0.2.0
targets:
- type: system
  id: route-search
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero]
---

The [pathfinding](/systems/movement-and-terrain/#finding-a-way) could damage the memory of the game or crash it in these cases:

- on a map that it divides into more than 32,767 areas of connected cells
- when the terrain changed near the bottom or right edge of the playfield
- when a route was longer than 2,000 cells. The game no longer creates such a route
