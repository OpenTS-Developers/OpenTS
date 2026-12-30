---
title: Fix a memory error with buildings that extend past the 512 × 512 cell grid
category: fix
release: 0.2.0
targets: []
credit: [ZivDero, Rampastring]
---

If a building or anything else on the map extended past the edge of the grid of 512 × 512 cells, the game read invalid memory when it was placed or removed. Now it skips the cells outside the grid.

Rampastring wrote the Vinifera fix that this is based on.
