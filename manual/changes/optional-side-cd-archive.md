---
title: Fix campaigns not starting without a SIDECD archive for the player's side
category: fix
release: 0.2.0
targets:
- type: format
  id: mix
  effect: changed
credit: [ZivDero, dkeeton]
---

A campaign mission now starts even if there is neither `E<xx>SCD<nn>.MIX` nor `SIDECD<nn>.MIX` for the [side of the player](/formats/mix/#side-archives). Before, the game used the archives of the first side, and the mission didn't load if the first side had no such archive either.

The score screen then leaves out pictures and movies that are missing. But the map selection between two missions still needs its files. If your campaign doesn't include them, set [`SkipMapSelect=yes`](/keys/skipmapselect/) in its missions.

dkeeton wrote the ts-patches change that this is based on.
