---
title: Allow human players to get a random country and color in spawn.ini
category: feature
release: 0.3.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
---

`Side` and `Color` of a human player in [`spawn.ini`](/formats/spawn-ini/#players) can now be missing or `-1`. The game then chooses a [random country or color](/formats/launch-request/#random-countries-and-colors), as it does for AI players. Before, it rejected such a file.

All random countries and colors are now chosen before the map is loaded, first for the human players and then for the AI. This also applies to games from the menu. A random color is never one that is set for another player. Before, an AI player could get the color that was set for a later AI player. With the same `Seed`, AI players get different countries and colors than in earlier versions.
