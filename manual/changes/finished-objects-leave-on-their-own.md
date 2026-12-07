---
title: Send a player's finished objects out without the sidebar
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

A player's finished vehicle, aircraft or infantryman now leaves its factory as part of the game's own update instead of on a command the sidebar sent. One that waited because every factory was switched off leaves as soon as a factory is switched on again.
