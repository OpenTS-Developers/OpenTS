---
title: Fix players selling buildings to escape a demolition charge
category: fix
release: 0.3.0
targets:
- type: system
  id: capture
  effect: changed
- type: key
  id: UndeploysInto
  effect: changed
- type: key
  id: UndeploySound
  effect: changed
- type: key
  id: SellSound
  effect: changed
- type: key
  id: GenericClick
  effect: changed
credit:
- JoyfulShush
---

A [demolition charge](/systems/capture/#demolition-charges) prevented every sale of the building except one ordered by the player. Now the player can't sell it either, and a move order can't undeploy it. The countdown to the explosion continues.
