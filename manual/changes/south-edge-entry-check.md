---
title: Check the cell inside the map for south-edge entries
category: fix
release: 0.3.0
targets:
- type: action
  id: TACTION_REINFORCEMENTS
  effect: changed
- type: action
  id: TACTION_REINFORCEMENTS_SPECIAL
  effect: changed
credit: [ZivDero]
---

An object entering from the south edge now needs a clear cell next to its entry cell, on the map side, as entries from the other three edges always did. When the object has a destination, that cell must also lie in the destination's movement zone. The south edge used to test the destination itself in place of that cell. A unit standing on the destination, or a destination the object could not enter, made every south entry cell fail, so a reinforcement with a destination did not arrive. Without a destination, no cell on the map side was checked, so an object could enter at a cell with no way onto the map.
