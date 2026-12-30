---
key: DirtRoadCurve
summary: First of the tile sets with dirt roads for random maps.
see_also: [DirtRoadJunction, DirtRoadStraight, DirtRoadSlopes]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The random map generator expects 101 tiles from here on, in the same order as in the original theaters. They can be in several sets that follow each other:

| Tiles | Contents |
| --- | --- |
| 1 to 24 | Curves |
| 25 to 35 | Junctions, the set for [`DirtRoadJunction`](/keys/dirtroadjunction/) |
| 36 to 101 | Straight roads and ends, but tiles 51, 68, 84 and 101 are never used |

Without them, random maps show wrong tiles or can crash the game.
