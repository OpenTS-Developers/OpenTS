---
title: Fix the game waiting for the wrong player after somebody has left
category: fix
release: 0.3.0
targets:
- type: system
  id: network-synchronization
  effect: changed
- type: system
  id: reconnect-dialog
  effect: changed
credit:
- ZivDero
---

In matches with three or more players, the game could mix up the players' connections when somebody quit or was removed in the out-of-sync window. It then waited for a player who was still there and could even remove them, or the match went out of sync.

A computer could also wait without end for a player whose base the AI had already taken over. Now it removes them when the [countdown](/systems/reconnect-dialog/#waiting-for-a-player) ends.
