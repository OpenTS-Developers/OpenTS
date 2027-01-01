---
title: Fix the Move to Cell mission sending teams to the wrong cell
category: fix
release: 0.1.0
targets:
- type: mission
  id: TMISSION_MOVECELL
  effect: changed
- type: key
  id: NewINIFormat
  effect: changed
credit: [ZivDero]
---

[Move to Cell](/mapping/missions/tmission-movecell/) now reads its number as `Y × 1000 + X` in maps with [`NewINIFormat=4`](/keys/newiniformat/) or higher, and as `Y × 128 + X` in older ones. Before, it always used `128`, so on newer maps the team went to another place or off the map. If you have worked around this in your map, enter the right number now.

If the cell isn't on the map, the team now gets no destination.
