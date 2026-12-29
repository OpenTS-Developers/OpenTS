---
title: Fix the AI ignoring all but the first refinery and harvester in its lists
category: fix
release: 0.2.0
targets:
- type: key
  id: HarvesterUnit
  effect: changed
- type: key
  id: BuildRefinery
  effect: changed
- type: key
  id: BuildWeapons
  effect: changed
credit: [ZivDero, AlexB]
---

The AI only counted the first refinery in [`BuildRefinery`](/keys/buildrefinery/) and the first harvester in [`HarvesterUnit`](/keys/harvesterunit/). If the AI had a refinery or harvester from farther down the corresponding list, it sold its base to replace that refinery or harvester. It also didn't build a new harvester then. Now all entries of both lists count.

When the AI builds a refinery or a harvester, it now uses the first one in the list that has its country in [`Owner`](/keys/owner/), or the first in the list if there is none. It chooses the war factory from [`BuildWeapons`](/keys/buildweapons/) in the same way when it calculates what a new harvester costs.

Harvesters spread out over a Tiberium field according to how many of them the player has. This number now includes all types in `HarvesterUnit`, not only the first one.

An empty `BuildRefinery` or `HarvesterUnit` no longer crashes the game.

AlexB is credited for the ts-patches bundle that first read these lists whole.
