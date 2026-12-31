---
key: ShorePieces
summary: Tile set with the shores.
see_also: [WaterSet]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The set has 42 tiles. Random maps need them in the same order as in the original theaters. Vehicle transports can't load units on any of them.

Set it in every theater. Without the set, the game treats clear ground as shore, so vehicle transports don't load units there. Random maps can also crash the game.
