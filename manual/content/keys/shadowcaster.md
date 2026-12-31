---
key: ShadowCaster
summary: Makes the cliffs of this set cast shadows.
section: theaters#cliff-shadows
see_also: [ShadowTiles, TilesInSet]
when_omitted:
  kind: value
  value: "no"
---

:::danger
Don't use `ShadowCaster=yes` on more than five tile sets of a theater, or the game can crash. Sets with `ShadowTiles=0` count too.
:::

If one of these sets starts fewer than 40 tiles after another, its shadows can be wrong.

Only the 21st to 33rd tiles of the set cast a shadow, each with one of the first 12 frames of `C_SHADOW.SHP`. The next two frames are for the 5th and 7th tiles of [`SlopeSetPieces`](/keys/slopesetpieces/) and [`SlopeSetPieces2`](/keys/slopesetpieces2/), whose sets also need `ShadowCaster` and `ShadowTiles`.
