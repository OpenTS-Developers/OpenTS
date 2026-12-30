---
title: Fix units being able to board docked aircraft
category: fix
release: 0.3.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
---

Units could get an order to enter an aircraft while it was docked at a building, such as a helipad. They could also enter a carryall with [`Passengers`](/keys/passengers/) that already had a vehicle aboard. Now the no-enter cursor appears in both cases.
