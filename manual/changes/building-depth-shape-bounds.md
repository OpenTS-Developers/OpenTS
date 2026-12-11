---
title: Draw tall building art without crashing
category: fix
release: 0.3.0
targets: []
credit: [ZivDero]
---

A structure whose art reached above or beside the shared building depth shape could crash the game while drawing. The depth shape now has no edges: it keeps rising toward the top of the art and falling toward its sides, so tall and wide art sorts against other objects by the same rule as the rest of the structure. The game builds the shape itself and no longer reads `BUILDNGZ.SHP`.
