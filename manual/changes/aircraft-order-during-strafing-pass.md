---
title: Fix aircraft ignoring orders during a strafing run
category: fix
release: 0.3.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit:
- ZivDero
---

If an order to move, patrol or enter a building came between two shots of a [strafing run](/systems/aircraft-operations/#strafing), the aircraft ignored it, and usually flew to a landing pad instead. Now it carries out the order.
