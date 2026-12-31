---
title: Fix aircraft ending their move order before they have landed
category: fix
release: 0.1.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit: [ZivDero, hifi]
---

An aircraft's move order now ends when the aircraft stops moving, even if it entered the destination cell earlier. If it can't land there anymore, it looks for another place, as before.
