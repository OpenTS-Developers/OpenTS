---
title: The Deploy Object hotkey also unloads aircraft
category: fix
release: 0.3.0
targets:
- type: command
  id: DeployObject
  effect: changed
- type: system
  id: aircraft-operations
  effect: changed
- type: key
  id: Passengers
  effect: changed
- type: key
  id: IsLimpetMine
  effect: changed
- type: key
  id: IsMobileWar
  effect: changed
credit:
- JoyfulShush
- Rampastring
---

With the [Deploy Object](/commands/deployobject/) hotkey, an aircraft now unloads its passengers, and a [carryall](/systems/transports/#carryalls) puts down its vehicle. Before, the hotkey had no effect on aircraft.

Transports without passengers now ignore the hotkey. Before, an empty vehicle switched to the `Guard` mission.

A click on a loaded aircraft that is flying over a building now gives it the order to unload, as the hotkey does. Before, this only worked after it had left the cells of the building.

Buildings ignore the hotkey. It never made them undeploy: a limpet mine only switched to the `Guard` mission, and a mobile war factory with `WeaponsFactory=yes` only played its deploy sound.

Rampastring wrote the Vinifera feature that this is based on.
