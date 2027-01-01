---
title: Add a damage radius in cells to warheads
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
- type: system
  id: destruction-and-debris
  effect: changed
credit:
- ZivDero
---

With [`CellSpread`](/keys/cellspread/), a warhead does damage in a radius of any size, and [`PercentAtMax`](/keys/percentatmax/) sets how much of it is left at the edge. Warheads without `CellSpread` work as before.
