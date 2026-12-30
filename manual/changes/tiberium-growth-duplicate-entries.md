---
title: Fix Tiberium growing too slowly after a chain reaction
category: fix
release: 0.2.0
targets:
- type: system
  id: tiberium
  effect: changed
credit:
- ZivDero
---

Only a limited number of Tiberium cells [grow](/systems/tiberium/#growing-and-spreading) in each round. The same cell could be scheduled many times, most often after a chain reaction in a field, and counted toward the limit each time without growing. So Tiberium grew slowly for a while. Now each cell is scheduled only once.
