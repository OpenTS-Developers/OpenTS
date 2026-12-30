---
title: Fix carryalls ignoring new orders on the way to a vehicle
category: fix
release: 0.3.0
targets:
- type: system
  id: transports
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

If a [carryall](/systems/transports/#carryalls) was ordered to a service depot or helipad during a pickup, it still flew to the vehicle and landed on it. Now the new order cancels the pickup. The [Stop Object](/commands/stopobject/) hotkey cancels it too.

JoyfulShush is credited for the Vinifera fix that this follows.
