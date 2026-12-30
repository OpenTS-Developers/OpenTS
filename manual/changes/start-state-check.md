---
title: Multiplayer matches with different maps or rules now end at the start
category: fix
release: 0.3.0
targets:
- type: system
  id: out-of-sync-recovery
  effect: changed
credit:
- ZivDero
---

If the players had different maps, rules or types of units and buildings, a new match started anyway and went out of sync later. Now the computers compare what they have loaded, and if it is different, the match ends before the first frame with [`Scenarios don't match.`](/systems/reconnect-dialog/#scenarios-dont-match) Each player's debug log has a checksum for every part of the game, which shows [what is different](/using/out-of-sync-reports/#different-files). For resumed saved games, nothing changes.
