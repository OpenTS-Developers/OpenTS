---
title: Selling and undeploying a structure are separate orders
category: fix
release: 0.3.0
targets:
- type: key
  id: UndeploysInto
  effect: changed
- type: action
  id: TACTION_SELL_ATTACHED
  effect: changed
credit:
- JoyfulShush
---

Selling a structure that names an `UndeploysInto=` vehicle now pays its refund and takes it off the map instead of turning into the vehicle, and it releases survivors like any other sold structure. Selling a construction yard therefore leaves its crew and plays the "structure sold" announcement, while a move order that cannot undeploy a structure leaves it in place instead of selling it.
