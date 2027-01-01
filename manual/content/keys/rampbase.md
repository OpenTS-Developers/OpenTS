---
key: RampBase
summary: Tile set with the slopes of one cell.
see_also: [RampSmooth, MMRampBase, SlopeSetPieces, CliffRamps]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The game uses them when a crater changes the height of the ground. Without the set, this can crash the game. The 20 tiles have this order:

| Tiles | Slope |
| --- | --- |
| 1 to 4 | Straight, down to the west, north, east and south |
| 5 to 8 | One corner raised |
| 9 to 12 | Three corners raised |
| 13 to 16 | Steep, with one corner two levels high |
| 17 to 20 | Two opposite corners raised |
