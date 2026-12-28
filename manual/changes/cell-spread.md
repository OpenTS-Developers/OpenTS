---
title: Add a blast radius in cells for warheads
category: feature
release: 0.3.0
targets:
- type: key
  id: CellSpread
  effect: added
- type: key
  id: PercentAtMax
  effect: added
- type: system
  id: warheads
  effect: changed
credit: [mvdhout1992, ZivDero]
---

A warhead in `rules.ini` can now set the radius of its blast in cells with `CellSpread=`. Damage falls evenly from the impact to the `PercentAtMax=` share at the edge, and the blast can damage walls and set off Tiberium in every cell it reaches. A larger `CellSpread` widens the blast, and a larger `PercentAtMax` leaves more damage at its edge.

ZivDero is credited for the Vinifera feature the settings follow.
