---
title: Fix crashes with fog of war when something is at the edge of the view
category: fix
release: 0.2.0
credit: [Krisztiaan]
targets:
- type: system
  id: map-visibility
  effect: changed
---

With [fog of war](/systems/map-visibility/#fog-of-war), the game could crash during loading or playing if a building, terrain object, overlay or smudge under the fog was at the edge of the view.

Buildings under the fog now have the colors of their owner, as they do without fog, unless they have [`TerrainPalette=yes`](/keys/terrainpalette/). Before, they used wrong colors, and this could also crash the game later.
