---
key: ClearTile
summary: Tile set with clear ground.
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

Make it the first set of the theater and enter `0`, because the game always treats the first tile of the theater as clear ground. The first tile of the set is also used for cells without a tile and for flat ground after a crater. Without `ClearTile`, the game can crash.
