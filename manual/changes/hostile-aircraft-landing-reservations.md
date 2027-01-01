---
title: Fix aircraft of enemies blocking each other's landing places
category: fix
release: 0.1.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit: [ZivDero]
---

The destination of an aircraft now only blocks the cell for other aircraft of the same player, and for allied aircraft if the alliance is mutual. Before, enemies could prevent each other from landing by choosing the same cell again and again. An aircraft that is already in the cell still blocks it for everyone.
