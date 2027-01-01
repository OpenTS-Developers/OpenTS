---
title: Fix the game speed after a save is loaded during a multiplayer match
category: fix
release: 0.3.0
targets:
- type: format
  id: save-games
  effect: changed
credit:
- ZivDero
---

When the host [loaded a save](/formats/save-games/#loading-during-a-match), the match went on at the speed that it had just before loading. Now it has the speed at which the save was made.
