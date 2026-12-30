---
key: CliffSet
summary: Tile set with the cliffs for random maps.
see_also: [CliffRamps, CrystalCliff, WaterCliffs, DestroyableCliffs]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

Only the random map generator uses this setting. On other maps, the tiles work without it. The generator needs all 40 cliffs in the same order as in the original theaters. Without the set, random maps show wrong tiles or can crash the game.
