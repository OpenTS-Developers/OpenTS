---
title: Fix allies with shared control not being able to undeploy buildings
category: fix
release: 0.3.0
targets:
- type: system
  id: shared-control
  effect: changed
- type: system
  id: network-packet-validation
  effect: changed
credit:
- JoyfulShush
---

An ally with [shared control](/systems/chat/#shared-control) could select a building and give it a move order, but the building didn't undeploy. Now it does, if it can become a vehicle. Only the owner can sell it, repair it, or switch its power on or off, as before.
