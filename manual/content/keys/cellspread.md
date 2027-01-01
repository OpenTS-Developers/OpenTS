---
key: CellSpread
summary: Damage radius of the warhead, in cells.
section: warheads#explosion-radius
see_also: [PercentAtMax, Spread]
when_omitted:
  kind: value
  value: "-1"
---

With a negative value, [`Spread`](/keys/spread/#scope-warheadtype) is used instead.

With `0`, a shot has to hit a unit exactly, or a building in any of its cells. Everything next to it takes no damage. With [`SnapToCellCenter=yes`](/keys/snaptocellcenter/), it only damages units at the exact center of the cell.
