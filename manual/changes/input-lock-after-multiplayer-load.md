---
title: Fix locked controls after loading during a multiplayer match
category: fix
release: 0.3.0
targets:
- type: system
  id: trigger-springing
  effect: changed
- type: action
  id: TACTION_LOCK_INPUT
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

When a saved game was loaded during a multiplayer match, the game kept the lock from [Lock input](/mapping/actions/taction-lock-input/) of the match before. Now it uses the one from the saved game.

JoyfulShush is credited for the Vinifera fix that this follows.
