---
title: Fix Shift-clicks replacing the selection when a medic or repair vehicle is selected
category: fix
release: 0.3.0
targets:
- type: system
  id: band-selection
  effect: changed
credit:
- ZivDero
---

With a medic or a repair vehicle selected, a Shift-click on a unit that it couldn't heal selected only this unit. Now the unit is [added to the selection or removed from it](/systems/band-selection/).
