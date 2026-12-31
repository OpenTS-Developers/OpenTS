---
title: Add damage for each cell of a building to warheads
category: feature
release: 0.3.0
targets:
- type: key
  id: BuildingDamagePerCell
  effect: added
- type: system
  id: warheads
  effect: changed
credit:
- ZivDero
---

With [`BuildingDamagePerCell=yes`](/keys/buildingdamagepercell/), an explosion of a warhead with [`CellSpread`](/keys/cellspread/) damages a building once for each of its cells in the radius, as in Red Alert 2. It can be set for single warheads, or for all of them in `[CombatDamage]`.
