---
title: Let a finished object leave through another factory when its own is blocked
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
- type: key
  id: WeaponsFactory
  effect: changed
credit: [ZivDero, Rampastring]
---

A finished vehicle or infantryman whose factory cannot let it out yet now leaves through another of the house's factories that can build it, starting with the one nearest the first factory, and uses that factory's rally point. This covers a war factory still unloading, a barracks still letting out the previous infantryman, and a factory with every cell beside it taken. Before, only a war factory still unloading passed the object on, and only to an idle war factory of exactly the same type, so a ship waited at a busy naval yard while a naval yard of another type stood free.

A computer house's factory does the same, using only factories that are not building or holding an object of their own, before it waits [`PlacementDelay`](/keys/placementdelay/) minutes.

Infantry reinforcements that a map sends out of a war factory still unloading are no longer let out through another war factory of the same type. They do not appear, as before when the house had no idle war factory of that type.

Rampastring is credited for the Vinifera change this follows.
