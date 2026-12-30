---
title: Fix an invisible vehicle being left behind when a building can't undeploy
category: fix
release: 0.2.0
targets:
- type: key
  id: UndeploysInto
  effect: changed
credit: [ZivDero]
---

If the game couldn't place the vehicle in [`UndeploysInto`](/keys/undeploysinto/), the player got a refund, but also had a vehicle that never appeared on the map. Now the player only gets the refund.
