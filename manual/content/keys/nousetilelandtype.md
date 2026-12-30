---
key: NoUseTileLandType
summary: Sets whether the cell has the land type of the overlay or of the tile below it.
section: terrain#overlays
see_also: [Land, Wall, Tiberium]
when_omitted:
  kind: value
  value: "yes"
---

`no` has no effect on overlays with [`Land=Wall`](/keys/land/) or `Land=Railroad`, and Tiberium still has the land type `Tiberium`.

If you set `no`, leave out [`Land`](/keys/land/). If the section of the land type in `Land` has `Wheel=0%`, units find no way through the cell, even when the tile is passable.

With `yes`, the tile below doesn't blend with the tiles around it, and its animation doesn't start.
