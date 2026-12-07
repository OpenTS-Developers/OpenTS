---
title: Keep the vehicles a refinery that is also a vehicle factory builds
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
credit:
- ZivDero
---

A structure that is both a refinery or weeder and a vehicle factory (`Factory=UnitType`) now keeps the vehicles it builds. Before, each vehicle appeared beside the structure and was then removed and refunded. No structure in the game's rules combines the two.
