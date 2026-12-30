---
key: IceShoreSet
summary: Tile set with the ground next to ice on random maps.
see_also: [Ice1Set, Ice3Set]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The set has 48 tiles. Only the random map generator uses this setting, for tundra maps. When ice breaks or grows during a game, these tiles don't change. Without the set, the ground next to ice shows wrong tiles.
