---
key: DirtRoadJunction
summary: Tile set with the junctions of dirt roads for random maps.
see_also: [DirtRoadCurve, DirtRoadStraight, DirtRoadSlopes]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

It has 11 tiles, and every dirt road starts with one of them. The set has to come directly after the 24 curves of [`DirtRoadCurve`](/keys/dirtroadcurve/), or the roads don't fit together.
