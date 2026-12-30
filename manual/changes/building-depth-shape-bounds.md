---
title: Fix a crash when a building with tall artwork is drawn
category: fix
release: 0.3.0
targets: []
credit: [ZivDero]
---

Buildings with artwork that went beyond the top or the sides of the [depth shape](/systems/building-animations/#lighting-and-depth) could crash the game. Now the depth shape has no edges, so units next to tall and wide buildings are drawn in the right order too.

The game no longer uses `BUILDNGZ.SHP`. If your mod has its own version of this file, it has no effect anymore.
