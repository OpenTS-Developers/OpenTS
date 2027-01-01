---
key: MinDamage
scope: warheadtype
label: Warheads
summary: The least damage that this warhead does to targets close to the center of the explosion.
section: warheads#explosion-damage
see_also: [Verses, MaxDamage, Spread]
when_omitted:
  kind: inherited
  note: "The [`MinDamage`](/keys/mindamage/#scope-global-rules) in `[CombatDamage]`. Negative values do the same."
---

It applies to targets closer than 12 × [`Spread`](/keys/spread/#scope-warheadtype) leptons to the center, or 8 leptons with `Spread=0`. A cell is 256 leptons, so with a low `Spread`, only direct hits get it.

With [`CellSpread`](/keys/cellspread/), it applies to all targets in the radius.

If a warhead should do no damage to an armor type, set `MinDamage=0` in addition to the `0%` in [`Verses`](/keys/verses/).
