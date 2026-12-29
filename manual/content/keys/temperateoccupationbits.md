---
key: TemperateOccupationBits
summary: "Which places for infantry a terrain object blocks in its cell, in all theaters that aren't arctic."
section: terrain#blocked-cells
see_also: [SnowOccupationBits, Foundation]
when_omitted:
  kind: value
  value: "7"
  note: The terrain object blocks the whole cell.
---

It is used in all theaters without [`IsArctic=yes`](/keys/isarctic/). Set [`SnowOccupationBits`](/keys/snowoccupationbits/) too, or the terrain object blocks its whole cell in the others.

With `0`, infantry with `MovementZone=Infantry` or `InfantryDestroyer` can use the whole cell, but vehicles still can't enter it.
