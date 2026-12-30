---
key: RampSmooth
summary: Tile set with softer versions of straight slopes, for where they begin or end.
see_also: [RampBase, MMRampBase, SlopeSetPieces]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The game automatically puts them in place of the first four tiles of [`RampBase`](/keys/rampbase/). Without the set, slopes show wrong tiles, or the game can crash. The 12 tiles have this order:

| Tiles | Slope down to the |
| --- | --- |
| 1 to 3 | West |
| 4 to 6 | North |
| 7 to 9 | East |
| 10 to 12 | South |

In each group, the first tile is for level ground below the slope, the second for level ground above it, and the third for both.
