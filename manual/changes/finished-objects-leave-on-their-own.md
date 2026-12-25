---
title: Let a waiting finished object leave when a factory is switched back on
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
- type: system
  id: sidebar
  effect: changed
credit:
- ZivDero
---

A player's finished vehicle, aircraft or infantryman that waits because every factory of its kind is switched off now leaves as soon as one is switched on again. Before, it also needed a click on its cameo.
