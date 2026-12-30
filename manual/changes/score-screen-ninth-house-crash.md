---
title: Fix the score screen crashing when Neutral or Special takes part in a match with eight players
category: fix
release: 0.2.0
targets:
- type: system
  id: multiplayer-score-screen
  effect: changed
credit: [ZivDero]
---

The game crashed after a match with eight players if the map set [`MultiplayPassive=no`](/keys/multiplaypassive/) for `Neutral` or `Special`. The score screen now shows eight players at most and leaves out all others.
