---
key: PavedRoadEnds
summary: Tile set with the ends of paved roads for random maps.
see_also: [PavedRoads, PavedRoadSlopes]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The four tiles are the ends in the east, north, west and south, in this order. Without the set, a random map with a town or a low bridge can crash the game.
