---
title: Fix passengers disappearing when an aircraft has no room to unload
category: fix
release: 0.1.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit: [ZivDero, Iran]
---

An aircraft with passengers now can't unload while there is a building in its cell. A passenger that finds no room is put back into the aircraft. Before, it could be lost.
