---
title: Fix reinforcements from the south edge not arriving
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

[Reinforcements](/mapping/actions/taction-reinforcements/) with a destination didn't arrive from the south edge of the map if a unit stood at the destination, or if they couldn't enter it. Without a destination, they could come in at a place from which there was no way onto the map.

Now the south edge works like the other three: the cell next to the edge has to be free, and if there is a destination, the units have to be able to get there from this cell.
