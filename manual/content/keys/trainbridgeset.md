---
key: TrainBridgeSet
summary: Tile set with the high railway bridges.
section: theaters#bridges
see_also: [BridgeSet, BridgeRepairHut, "system:capture"]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the tile set, such as `20` for `[TileSet0020]`. Set it even in a theater without railway bridges. Otherwise, the game treats clear ground as a railway bridge, and engineers can't repair road bridges there.

An engineer in a bridge repair hut repairs the railway bridge if one of its tiles is within 2 cells, and the road bridge otherwise.
