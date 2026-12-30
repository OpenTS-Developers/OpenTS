---
title: Fix secondary lasers using the settings of the primary weapon
category: fix
release: 0.3.0
targets:
- type: key
  id: IsLaser
  effect: changed
credit:
- ZivDero
---

The beam of a laser that was set as `Secondary` had the colors, duration and width of the primary weapon. Now it uses its own.
