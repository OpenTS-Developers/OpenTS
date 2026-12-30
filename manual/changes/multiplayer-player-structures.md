---
title: Fix missing buildings on maps that give them to a player's country
category: fix
release: 0.2.0
targets:
- type: format
  id: scenario-objects
  effect: changed
credit:
- ZivDero
- Iran
---

In skirmish and multiplayer, the game now places the buildings that `[Structures]` of the map gives to the country of the player at this computer. Before, they were missing on that player's computer, but not on the others, so the computers had different buildings.

Buildings of a [starting position](/formats/scenario-objects/#spawn-houses), such as `Spawn1`, now also appear for the player who starts there.

Iran wrote the CnCNet spawner patch that does the same.
