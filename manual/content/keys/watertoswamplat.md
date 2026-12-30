---
key: WaterToSwampLat
summary: Tile set with the transitions between swamp and other ground.
see_also: [ClearToRoughLat, SwampTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The 16 tiles have a [fixed order](/systems/theaters/#transitions). If the theater has [`SwampTile`](/keys/swamptile/) but no transitions, the edges show wrong tiles.
