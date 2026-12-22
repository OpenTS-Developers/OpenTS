---
title: Unload aircraft with the Deploy Object command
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

The Deploy Object command now accepts a loaded aircraft transport or a carryall carrying a vehicle, so an aircraft transport can unload its passengers with it and a carryall can set its vehicle down. Before, the command did nothing to aircraft.

A transport with nothing aboard no longer accepts the command. An empty vehicle transport used to switch to guard when it was given the command.

A loaded aircraft in flight over a building now accepts the unload order from a click as well as from the command. Before, the click was refused until the aircraft had left the building's cell.

Structures no longer accept the command. It never undeployed one: a limpet mine only switched to guard, and a mobile war factory with `WeaponsFactory=yes` ignored the order after the deploy sound played.

Rampastring is credited for the original Vinifera implementation this follows.
