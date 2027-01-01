---
key: ExpSpread
summary: Determines the radius of the explosions when units and buildings with Explodes=yes are destroyed. Higher values make it smaller.
section: destruction-and-debris#exploding-units-and-buildings
see_also: ["Explodes", "CollateralDamageCoefficient", "Strength", "MaxDamage"]
when_omitted:
  kind: value
  value: ".5"
---

Higher values also make most explosions weaker, because the damage is multiplied by the radius in whole cells. With the default of `.5`, a unit with [`Strength=100`](/keys/strength/#scope-aircrafttype) and [`CollateralDamageCoefficient=1`](/keys/collateraldamagecoefficient/) explodes with a radius of 2 cells and 200 damage. With `Strength=200`, it has the maximum radius of 3 cells and 600 damage.

The cells that explode always form a square: 3x3 cells up to a radius of 1, 5x5 up to 2, and 7x7 above that. Each of them also damages the cells next to it.

If the warhead has a [`CellSpread`](/keys/cellspread/), `ExpSpread` only changes the damage.
