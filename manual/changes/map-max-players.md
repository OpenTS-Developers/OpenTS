---
title: Fix the list of multiplayer maps using MinPlayers as the highest number of players
category: fix
release: 0.1.0
targets:
- type: key
  id: MaxPlayers
  effect: added
credit: [ZivDero, tomsons26]
---

The game now reads [`MaxPlayers`](/keys/maxplayers/) from map packs and multiplayer maps, so it can be different from [`MinPlayers`](/keys/minplayers/). Before, `MinPlayers` was used for both. Neither of them limits how many players can join.
