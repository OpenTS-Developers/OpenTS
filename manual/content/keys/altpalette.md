---
key: AltPalette
summary: Draws the animation with the unit palette instead of ANIM.PAL.
section: animations#palette
see_also: ["ShouldUseCellDrawer", "UseNormalLight", "Tiled"]
when_omitted:
  kind: value
  value: "no"
---

This palette depends on the theater: `UNITTEM.PAL` in temperate and `UNITSNO.PAL` in snow. The remap always uses the first color in `[Colors]`, not the color of the owner.

It has no effect with [`Tiled=yes`](/keys/tiled/), and on animations of buildings only works together with `ShouldUseCellDrawer=no`.
