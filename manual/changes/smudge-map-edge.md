---
title: Fix large craters and scorch marks reaching over the edge of the map
category: fix
release: 0.3.0
targets:
- type: system
  id: terrain
  effect: changed
credit:
- ZivDero
---

Only the top cell of a [smudge](/systems/terrain/#smudges) had to be on the map. Now all of its cells have to be.
