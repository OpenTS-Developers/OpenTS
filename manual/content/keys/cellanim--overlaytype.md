---
key: CellAnim
scope: overlaytype
label: Overlays
summary: Animation that starts when this overlay appears in a cell.
section: terrain#animated-overlays
see_also: ["system:tiberium", Overrides, Tiberium]
when_omitted:
  kind: value
  value: none
---

The animation appears 36 pixels lower on the screen than the cell, so draw it higher in its frames, or set [`YDrawOffset=-36`](/keys/ydrawoffset/) on it.

With a `CellAnim`, the overlay doesn't need an SHP file of its own.

`CellAnim` has no effect on walls, tracks or veinhole monsters.
