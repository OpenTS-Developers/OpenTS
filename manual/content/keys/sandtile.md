---
key: SandTile
summary: Tile set with plain sand.
see_also: [ClearToSandLat]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

Only the first tile is used. Also set the transitions in [`ClearToSandLat`](/keys/cleartosandlat/). Without them, the ground has square edges. Without `SandTile`, random desert maps can crash the game.
