---
key: CliffRamps
summary: Tile set with the slopes that random maps treat like cliffs.
see_also: [CliffSet, WaterCliffs, RampBase, SlopeSetPieces]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The random map generator treats 20 tiles, starting with the first of this set, like [`CliffSet`](/keys/cliffset/) and doesn't build roads or towns there. Only the random map generator uses this setting. On other maps, the tiles work without it.
