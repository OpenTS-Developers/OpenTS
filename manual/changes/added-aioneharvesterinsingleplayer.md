---
title: Allow modders to decide if the AI is fixed to exactly one harvester per refinery in campaign
category: feature
release: 0.3.0
targets:
- type: key
  id: AIOneHarvesterInSingleplayer
  effect: added
credit:
- JoyfulShush
- Rampastring
---

Modders can now choose whether AI houses in campaign are always limited to one harvester (as in the original Tiberian Sun) or not. When set to `AIOneHarvesterInSingleplayer=no`, it uses the values of `AIHarvestersPerRefinery` for the appropriate difficulty level.

Credits to Rampastring for their original Vinifera implementation.
