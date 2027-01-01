---
title: Fix the lines beside a laser only showing red
category: fix
release: 0.3.0
targets:
- type: key
  id: LaserOuterColor
  effect: changed
- type: key
  id: LaserOuterSpread
  effect: changed
credit:
- ZivDero
---

Only the red of [`LaserOuterColor`](/keys/laseroutercolor/) was visible, except at the lowest detail level. Now green and blue work too.
