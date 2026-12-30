---
title: Fix the game not starting without MULTI.MIX and the MAPS archives
category: fix
release: 0.2.0
targets:
- type: format
  id: mix
  effect: changed
credit:
- ZivDero
---

`MULTI.MIX` and all `MAPS*.MIX` archives are now optional. If a mod had its maps as loose files, or its multiplayer files in other archives, the game closed when it started, without an error message.

The game [still requires](/formats/mix/#search-order) `CACHE.MIX`, `CONQUER.MIX` and `SOUNDS.MIX`. With Firestorm installed, it also requires `SOUNDS01.MIX`.
