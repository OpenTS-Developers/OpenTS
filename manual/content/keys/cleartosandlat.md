---
key: ClearToSandLat
summary: Tile set with the transitions between sand and other ground.
see_also: [ClearToRoughLat, SandTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The 16 tiles have a [fixed order](/systems/theaters/#transitions). If the theater has [`SandTile`](/keys/sandtile/) but no transitions, the edges of sand are square. On random maps, rocks for sand then also appear on clear ground.
