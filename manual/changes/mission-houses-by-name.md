---
title: Fix missions getting the wrong houses if their list leaves countries out
category: fix
release: 0.3.0
targets:
- type: system
  id: mission-settings
  effect: changed
- type: format
  id: rules-registries
  effect: changed
- type: key
  id: Player
  effect: changed
credit:
- ZivDero
---

The game only counted the lines of `[Houses]` in a mission and created that many houses from the start of the rules. If a country was left out, others could be missing, and the game crashed if that was the player's. Now it creates the [houses that are listed](/systems/mission-settings/#mission-houses), and always `Neutral`, `Special` and the player's house. Without a list, every country of the rules gets a house.

Missions that list all countries of the rules work as before.
