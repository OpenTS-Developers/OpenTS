---
key: GreenTile
summary: Tile set with plain green ground.
see_also: [ClearToGreenLat]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

Only the first tile is used. Also set the transitions in [`ClearToGreenLat`](/keys/cleartogreenlat/). Without them, the ground has square edges. Without `GreenTile`, random maps with the temperate or mutated biome can crash the game.
