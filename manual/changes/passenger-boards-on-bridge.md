---
title: Fix passengers dying after they entered a transport on a bridge
category: fix
release: 0.2.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

If a passenger entered a transport that was standing on a bridge, the passenger was destroyed the first time it moved to another cell after getting out. Now it can move like any other.
