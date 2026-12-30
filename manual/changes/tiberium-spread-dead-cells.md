---
title: Fix harvested Tiberium fields stopping the spread of their Tiberium type
category: fix
release: 0.2.0
targets:
- type: system
  id: tiberium
  effect: changed
credit:
- ZivDero
---

Only a limited number of Tiberium cells [spread](/systems/tiberium/#growing-and-spreading) in each round. Cells that couldn't spread because their Tiberium had been harvested or something stood on them counted toward the limit. If there was room for Tiberium in at least two cells next to them, they did so again in the next round. So a handful of harvested cells was enough to make it look as if this type of Tiberium had stopped spreading. These cells no longer count toward the limit.
