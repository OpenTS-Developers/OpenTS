---
title: Fix buildings undeploying when they are sold, and being sold when they can't undeploy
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

If a building with [`UndeploysInto`](/keys/undeploysinto/) is sold, it no longer turns into its vehicle. Its owner gets the refund, and survivors come out as with any other building. When a Construction Yard is sold, its crew comes out and EVA says that the building has been sold.

If a building can't undeploy after a move order, it now stays where it is. Before, it was sold.
