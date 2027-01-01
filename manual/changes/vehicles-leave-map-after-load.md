---
title: Fix vehicles staying outside the map after loading a save
category: fix
release: 0.3.0
targets:
- type: format
  id: save-games
  effect: changed
credit:
- EJ
---

If the game was saved while a vehicle was driving off the map, the vehicle stayed outside the map after loading and was never removed. Now it leaves as usual.
