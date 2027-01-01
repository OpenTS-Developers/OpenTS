---
title: Fix harvested Tiberium missing from the economy after a mission
category: fix
release: 0.3.0
targets:
- type: system
  id: campaign-progression
  effect: changed
- type: format
  id: stats-dmp
  effect: changed
credit:
- ZivDero
---

The score screen after a mission shows the economy as a percentage. One half of it is how much money the player has left, compared with the starting money and everything that was harvested. The harvested part was always `0`, so the percentage was too high and could be far above 100. In [`stats.dmp`](/formats/stats-dmp/#player-fields), `HRV?` was always `0` for the same reason.

Both now have the value of all Tiberium that the harvesters have unloaded, even if the silos were full.
