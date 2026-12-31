---
key: RoughTile
summary: Tile set with plain rough ground.
see_also: [ClearToRoughLat]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

Only the first tile is used. Also set the transitions in [`ClearToRoughLat`](/keys/cleartoroughlat/). Without them, the edges show wrong tiles. Random maps need both sets, or the game can crash.
