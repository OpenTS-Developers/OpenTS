---
key: PaveTile
summary: Tile set with plain pavement.
see_also: [ClearToPaveLat, MiscPaveTile]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The first tile is the plain one. The random map generator treats the first 16 tiles as pavement, and can crash the game without them when it builds a town. Also set the transitions in [`ClearToPaveLat`](/keys/cleartopavelat/). Without them, the ground has square edges.
