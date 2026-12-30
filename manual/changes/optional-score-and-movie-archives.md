---
title: Fix the game not starting without SCORES.MIX or the MOVIES archives
category: fix
release: 0.2.0
targets:
- type: format
  id: mix
  effect: changed
credit: [ZivDero, FunkyFr3sh]
---

`SCORES.MIX` and all `MOVIES*.MIX` archives are now optional. If the file of a music track or movie is missing, the game skips it.

FunkyFr3sh wrote the ts-patches change that this is based on.
