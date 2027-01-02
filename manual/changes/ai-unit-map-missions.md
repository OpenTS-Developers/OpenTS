---
title: Units of the AI now follow the mission from the map in skirmish and multiplayer
category: balance
release: 0.3.0
targets:
- type: format
  id: scenario-objects
  effect: changed
- type: system
  id: target-selection
  effect: changed
breaking: true
migration:
- In your maps for skirmish and multiplayer, check the missions of the units that belong to the AI or a neutral country, because the units now follow them.
credit:
- ZivDero
- Rampastring
---

In these games, the infantry, vehicles and aircraft of the AI and of neutral countries ignored their [mission in the map](/systems/target-selection/#starting-missions), such as `Hunt` or `Sleep`.

This is based on Rampastring's version for Vinifera.
