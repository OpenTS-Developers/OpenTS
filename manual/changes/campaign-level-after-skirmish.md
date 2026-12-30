---
title: Fix a wrong mission number in campaigns after a skirmish or LAN game
category: fix
release: 0.3.0
targets:
- type: system
  id: campaign-progression
  effect: changed
credit:
- ZivDero
---

The [mission number](/systems/campaign-progression/#mission-number) determines the default `TechLevel` of the houses in a mission, and whether the animated introduction plays. After a LAN game, a new campaign started with a number that depended on the position of the LAN map in the list of maps, and after a skirmish with the number from an earlier campaign. Now a skirmish or multiplayer match sets it back to `1`.
