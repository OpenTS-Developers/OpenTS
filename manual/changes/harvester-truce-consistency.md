---
title: Fix defeat and vehicle theft under the harvester truce
category: fix
release: 0.2.0
targets:
- type: key
  id: HarvesterUnit
  effect: changed
- type: key
  id: HarvesterImmune
  effect: changed
credit: [ZivDero, AlexB]
---

These fixes are for games with a [harvester truce](/systems/harvesting/#harvester-truce), which protects the vehicles in [`HarvesterUnit`](/keys/harvesterunit/).

In multiplayer without the short game option, players are defeated when they have only harvesters left. This only worked with the first type in `HarvesterUnit`, so a player with harvesters of another type stayed in the game. Now all types in the list count as harvesters.

Vehicle thieves could steal protected harvesters. Now they can't, and a click on the harvester selects it instead. This also applies to missions with [`HarvesterImmune=yes`](/keys/harvesterimmune/).

In multiplayer, the truce is a checkbox in the network lobby, or `HarvesterTruce` in the `[Settings]` section of [`spawn.ini`](/formats/spawn-ini/).

AlexB is credited for the ts-patches bundle that first read the whole list.
