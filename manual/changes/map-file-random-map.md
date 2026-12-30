---
title: Allow map files to have random terrain that is different in each match
category: feature
release: 0.2.0
targets:
- type: key
  id: RandomMap
  effect: added
- type: format
  id: spawn-ini
  effect: changed
- type: system
  id: map-generation
  effect: changed
credit:
- ZivDero
- dkeeton
---

A map file with [`RandomMap=yes`](/keys/randommap/) in `[Basic]` now gets its terrain from the map generator, with the settings from its `[RandomMap]` section, as in a [map seed file](/formats/map-seed/). The generator uses the seed of the match, so the map is the same for all players and different with each new seed.

The other settings of the file still work, such as rules and `FreeRadar`. The generator sets the size, ground level, theater and lighting of the map, `Player` in `[Basic]`, and `TechLevel` of the first country.

dkeeton wrote the ts-patches change that first made this possible.
