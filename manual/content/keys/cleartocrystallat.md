---
key: ClearToCrystalLat
summary: Tile set with the transitions between crystal ground and other ground.
see_also: [ClearToRoughLat, CrystalTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The 16 tiles have a [fixed order](/systems/theaters/#transitions). If the theater has [`CrystalTile`](/keys/crystaltile/) but no transitions, the edges show wrong tiles.

Crystal ground has no edge next to the crystal parts of [`CrystalCliff`](/keys/crystalcliff/).
