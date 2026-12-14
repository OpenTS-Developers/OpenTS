---
title: Queue move orders for aircraft
category: feature
release: 0.3.0
targets:
- type: system
  id: aircraft-operations
  effect: changed
credit:
- JoyfulShush
---

Hold Q and click each destination to give an aircraft several move orders at once. The aircraft visits the destinations in order, passing an intermediate one once it is within one cell of it, and lands at the last. A carryall can lift a vehicle and set it down in one queue: it stops at the queued vehicle and sets it down at the queued cell that ends the queue. An aircraft that looks for a docking bay on its own now ignores a bay that is in radio contact.
