---
key: BuildingDamagePerCell
scope: warheadtype
label: Warheads
summary: Explosions of this warhead damage a building once for each of its cells in the radius.
section: warheads#explosion-radius
see_also: [CellSpread, PercentAtMax, BuildingModifier]
when_omitted:
  kind: inherited
  note: "The [`BuildingDamagePerCell`](/keys/buildingdamagepercell/#scope-global-rules) in `[CombatDamage]`."
---

This only works if the warhead has a [`CellSpread`](/keys/cellspread/).

[`MinDamage`](/keys/mindamage/#scope-warheadtype) and [`MaxDamage`](/keys/maxdamage/) apply to each cell separately.
