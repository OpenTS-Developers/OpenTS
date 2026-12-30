---
key: PavedRoads
summary: Tile set with paved roads.
see_also: [PavedRoadEnds, PavedRoadSlopes, ClearToPaveLat, PaveTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The set has 15 tiles. Plain pavement gets no edge next to the first eight. Without the set, a random map with a town can crash the game.
