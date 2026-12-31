---
key: SwampTile
summary: Tile set with swamp and its decorations.
see_also: [WaterToSwampLat]
when_omitted:
  kind: value
  value: "-1"
  note: No tile set.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

The first tile is plain swamp, and the next eight are decorations for random maps. Also set the transitions in [`WaterToSwampLat`](/keys/watertoswamplat/). Without them, the edges show wrong tiles. Without `SwampTile`, random mutated maps can crash the game.

The set also needs [`RequiredForRMG=yes`](/keys/requiredforrmg/), or the decorations can be missing.
