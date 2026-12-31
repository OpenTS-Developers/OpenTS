---
key: BuildingDamagePerCell
scope: global-rules
label: Global default
summary: Explosions damage a building once for each of its cells in the radius, for warheads without their own value.
section: warheads#explosion-radius
see_also: [CellSpread, PercentAtMax, BuildingModifier]
when_omitted:
  kind: value
  value: "no"
---

This only affects warheads with a [`CellSpread`](/keys/cellspread/).
