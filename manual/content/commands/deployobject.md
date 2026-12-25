---
command_id: DeployObject
---

Gives the deploy order to each selected object that accepts it. A loaded aircraft transport and a carryall carrying a vehicle can take an unload order from it; [aircraft operations](/systems/aircraft-operations/#unloading-cargo) covers that order and the landing and building checks. A transport with nothing aboard takes no order from it, and neither does a structure or infantry.

[`DeploysInto`](/keys/deploysinto/) covers what a vehicle becomes, [`UndeploysInto`](/keys/undeploysinto/) covers the move order that packs up a structure, [`Passengers`](/keys/passengers/) covers a vehicle transport's deploy conditions, and [`IsMobileEMP`](/keys/ismobileemp/) covers the mobile EMP deploy.
