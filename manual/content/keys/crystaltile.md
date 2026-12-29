---
key: CrystalTile
summary: Tile set with plain crystal ground.
see_also: [ClearToCrystalLat]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

Only the first tile is used. Also set the transitions in [`ClearToCrystalLat`](/keys/cleartocrystallat/). Without them, the edges show wrong tiles. Without `CrystalTile`, random mutated maps can crash the game.
