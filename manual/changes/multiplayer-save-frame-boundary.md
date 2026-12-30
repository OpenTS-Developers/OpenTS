---
title: Fix multiplayer games being saved in the middle of a frame
category: fix
release: 0.1.0
targets:
- type: format
  id: save-games
  effect: changed
credit: [ZivDero]
---

A multiplayer game is now saved at the end of the frame, after destroyed units and buildings have been removed. If several players save during the same frame, there is only one save.

When a player has left the match for good, it can't be saved anymore, and a save that was already requested is canceled. The Save button is disabled, even after a restart of the mission, until a new game is chosen.
