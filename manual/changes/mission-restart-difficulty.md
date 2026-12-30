---
title: Fix the player's difficulty level changing when a mission is restarted
category: fix
release: 0.1.0
targets:
- type: system
  id: difficulty
  effect: changed
credit: [ZivDero, Rampastring]
---

After a restart, the player now has the [multipliers](/systems/difficulty/#multipliers) of the difficulty level that was chosen for the mission. Before, an older difficulty level from the campaign could replace it. What the mission takes over from the one before, such as money, global variables and the mission timer, stays the same.
