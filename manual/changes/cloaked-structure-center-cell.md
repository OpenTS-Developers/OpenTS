---
title: Judge a cloaked structure by its center cell
category: fix
release: 0.3.0
targets:
- type: system
  id: cloaking
  effect: changed
credit: [ZivDero]
---

Weapons fire at a cloaked enemy structure only when the attacker's house senses the structure's center cell. A structure larger than one cell could also be fired at when only the top-left cell of its footprint was sensed, although threat scans and the player's view already went by the center cell.
