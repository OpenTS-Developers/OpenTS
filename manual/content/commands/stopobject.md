---
command_id: StopObject
---

The selected units stop, abandon their target and forget all queued moves. They also leave their [waypoint path](/systems/waypoint-paths/#following-a-path). All except aircraft then switch to the [`Guard`](/systems/target-selection/#guarding) mission, so most of them still fire at enemies in range.

This also ends what they were doing before:

- **Harvesters** stop harvesting. To send them back to work, use the [Guard Object](/commands/guardobject/) hotkey. A harvester that is unloading at a refinery ignores Stop Object.
- **Vehicles that carry passengers** stop unloading and keep the rest. Aircraft don't stop.
- **Units on [`Area Guard`](/systems/target-selection/#area-guard)** no longer return to the place that they guarded.
- **Units waiting for a service depot, hospital or armory** no longer wait.

Armed buildings abandon their target too, but can choose the same one again.

A vehicle that is already turning to deploy still deploys. A move order can stop it.
