---
key: MinDamage
scope: global-rules
label: Global default
summary: The least damage that a hit does to targets close to the center of the explosion, for warheads without their own value.
section: warheads#explosion-damage
see_also: [Verses, MaxDamage, Spread]
when_omitted:
  kind: value
  value: "1"
---

It applies to targets closer than 12 × [`Spread`](/keys/spread/#scope-warheadtype) leptons to the center, or 8 leptons with `Spread=0`. A cell is 256 leptons.

With [`CellSpread`](/keys/cellspread/), it applies to all targets in the radius.

With the default, armor types with `0%` in [`Verses`](/keys/verses/) still lose 1 health per hit there. With `MinDamage=0`, they take no damage.

If it is higher than [`MaxDamage`](/keys/maxdamage/), `MaxDamage` is used.
