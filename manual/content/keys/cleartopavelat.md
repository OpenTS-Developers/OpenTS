---
key: ClearToPaveLat
summary: Tile set with the transitions between pavement and other ground.
see_also: [ClearToRoughLat, PaveTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The 16 tiles have a [fixed order](/systems/theaters/#transitions). If the theater has [`PaveTile`](/keys/pavetile/) but no transitions, the edges of pavement are square.

Pavement has no edge next to [`MiscPaveTile`](/keys/miscpavetile/), [`Medians`](/keys/medians/) and the first eight tiles of [`PavedRoads`](/keys/pavedroads/).
