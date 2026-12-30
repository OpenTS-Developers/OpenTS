---
key: WaterfallEast
summary: Tile set with the waterfalls to the east.
see_also: [WaterfallWest, WaterfallNorth, WaterfallSouth, WaterSet]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The set has 4 tiles: one end, two for the middle, and the other end. Vehicle transports can't load units on them.

If the theater has no waterfalls and isn't used for random maps, enter the number of [`WaterSet`](/keys/waterset/). Without the set, the game treats clear ground as water, so vehicle transports don't load units there. Random maps can also crash the game.
