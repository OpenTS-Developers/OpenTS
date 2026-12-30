---
title: Fix desyncs that weren't noticed after loading a multiplayer save
category: fix
release: 0.3.0
targets:
- type: format
  id: save-games
  effect: changed
- type: system
  id: network-synchronization
  effect: changed
credit:
- ZivDero
---

After a load, the computers didn't compare their results for as many frames as the match had already run. If the games became different in this time, nobody was told, and everyone played a different match. Now the comparison starts again after 256 frames, as in a new match.
