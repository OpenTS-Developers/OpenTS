---
title: Theaters can have more than 255 tile sets
category: fix
release: 0.1.0
targets:
- type: format
  id: theater-control
  effect: changed
credit: [ZivDero]
---

The number of [tile sets](/formats/theater-control/) in a theater control file no longer has a limit. Before, any further ones overwrote other memory.

If [`MarbleMadness`](/keys/marblemadness/) or [`NonMarbleMadness`](/keys/nonmarblemadness/) contains the number of a tile set that doesn't exist or has fewer tiles, the game now ignores it for the missing tiles and reports it in the debug log. Before, this could overwrite the numbers of the bridge tiles.
