---
key: SnowOccupationBits
summary: Which places for infantry a terrain object blocks in its cell, in arctic theaters.
section: terrain#blocked-cells
see_also: [TemperateOccupationBits, Foundation]
when_omitted:
  kind: value
  value: "7"
  note: The terrain object blocks the whole cell.
---

It is only used in theaters with [`IsArctic=yes`](/keys/isarctic/), by default only in snow. All others use [`TemperateOccupationBits`](/keys/temperateoccupationbits/).
