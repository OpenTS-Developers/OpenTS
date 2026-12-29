---
title: Fix neutral units and buildings revealing the map when their country becomes an ally
category: fix
release: 0.2.0
targets:
- type: key
  id: MultiplayPassive
  effect: changed
- type: key
  id: AllyReveal
  effect: changed
credit: [ZivDero, Rampastring]
---

In skirmish and multiplayer, infantry, vehicles and buildings of a country with [`MultiplayPassive=yes`](/keys/multiplaypassive/) don't reveal the map. But with [`AllyReveal=yes`](/keys/allyreveal/), all of them still revealed it once when the country allied with the player. Now they no longer do. Aircraft still reveal it.
