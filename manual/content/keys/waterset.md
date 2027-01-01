---
key: WaterSet
summary: Tile set with water.
see_also: [ShorePieces, ClearTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The set has 14 tiles, and the first is plain water. Maps with [`Fill=Water`](/keys/fill/) normally start with it. Vehicle transports can't load units on any of the tiles.

Set it in every theater. Without the set, the game treats clear ground as water, so vehicle transports don't load units there.
