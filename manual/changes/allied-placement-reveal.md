---
title: Fix new buildings of allies not revealing the map
category: fix
release: 0.2.0
targets:
- type: system
  id: map-visibility
  effect: changed
- type: key
  id: AllyReveal
  effect: changed
credit: [ZivDero, Rampastring]
---

In skirmish and multiplayer, a building that an ally places now immediately reveals the map around it for the player. Before, the area stayed under the shroud. This depends on [`AllyReveal`](/keys/allyreveal/): with `no`, new buildings of allies don't reveal anything. Missions work as before.
