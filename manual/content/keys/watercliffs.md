---
key: WaterCliffs
summary: Tile set with the cliffs at the water.
see_also: [CliffSet, CliffRamps, DestroyableCliffs]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The random map generator treats the 28 tiles like those in [`CliffSet`](/keys/cliffset/) and doesn't build roads or towns there. Only the random map generator uses this setting. On other maps, the tiles work without it.
