---
command_id: DeployObject
---

Works on all selected units, not only on one like a click. What a unit does depends on its type:

- **Transports** [unload](/systems/transports/#unloading). An empty one, or a vehicle on, under or right next to a bridge, doesn't do anything. A [carryall](/systems/transports/#carryalls) puts down its vehicle.
- **Other vehicles with [`DeploysInto`](/keys/deploysinto/)** [deploy](/systems/deploying/#deploying) into their building.
- **[Mobile EMPs](/systems/emp-pulse/#mobile-emp)** cause an EMP, but only if they are fully charged.

Infantry and buildings ignore the hotkey. To [undeploy](/systems/deploying/#undeploying) a building, give it a move order.
