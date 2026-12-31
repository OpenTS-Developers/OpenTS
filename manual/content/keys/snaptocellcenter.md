---
key: SnapToCellCenter
summary: Measures the distance for the damage from the center of the cell instead of the exact point of the explosion.
section: warheads#explosion-damage
see_also: [CellSpread, Spread]
when_omitted:
  kind: value
  value: "no"
---

All explosions on the ground of a cell then do the same damage to a target. This doesn't move the animation.

Vehicles that stand still are normally at the center of a cell, but infantry isn't. So with a low [`Spread`](/keys/spread/#scope-warheadtype) or [`CellSpread`](/keys/cellspread/), infantry takes less damage from a direct hit, or none.
