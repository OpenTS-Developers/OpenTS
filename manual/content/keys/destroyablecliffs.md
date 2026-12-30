---
key: DestroyableCliffs
summary: Tile set with the two cliffs that can collapse.
see_also: [CollapseChance, SlopeSetPieces, CliffSet]
when_omitted:
  kind: value
  value: "-2"
  note: No tile set, so no cliff can collapse.
---

The value is the number of the [tile set](/systems/theaters/#special-tile-sets), such as `21` for `[TileSet0021]`.

Explosions, railguns and sonic waves make them collapse with a chance of [`CollapseChance`](/keys/collapsechance/). The first cliff is replaced by the 1st and 2nd tiles of [`SlopeSetPieces`](/keys/slopesetpieces/), and the second by the 3rd and 4th. Units can then use the slope.

Players can attack these cliffs without the force-fire key, unless the warhead of the unit's `Primary` weapon has [`Fire=yes`](/keys/fire/).

:::danger
Also set `SlopeSetPieces`, and don't remove `XGRYMED1`, `XGRYMED2` and `XGRYSML1` from `[Animations]`, or the game can crash when a cliff collapses.
:::
