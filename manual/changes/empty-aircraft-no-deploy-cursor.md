---
title: Fix the missing no-deploy cursor on empty aircraft transports
category: fix
release: 0.3.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

If the player selects an empty aircraft with [`Passengers`](/keys/passengers/) and points at it, the no-deploy cursor now appears. Before, there was no sign that it had nothing to unload.
