---
key: ClearToGreenLat
summary: Tile set with the transitions between green ground and other ground.
see_also: [ClearToRoughLat, GreenTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The 16 tiles have a [fixed order](/systems/theaters/#transitions). If the theater has [`GreenTile`](/keys/greentile/) but no transitions, the edges of green ground are square.
