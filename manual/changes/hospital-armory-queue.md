---
title: Let visitors wait for a busy hospital, armory or service depot
category: feature
release: 0.3.0
targets:
- type: system
  id: repair
  effect: changed
- type: key
  id: Hospital
  effect: changed
- type: key
  id: Armory
  effect: changed
- type: key
  id: UnitRepair
  effect: changed
- type: command
  id: StopObject
  effect: changed
credit:
- JoyfulShush
---

An infantryman sent into a hospital or armory that is already serving someone now walks there and waits beside it, and enters when the building is free. Before, the cursor refused while the building served someone, so a second infantryman could not be sent in.

An infantryman that still has an order to enter when the building's visits are spent or the building is switched off is refused, and heads for the building's rally point when it has one; without one it tries to enter and is refused.

The enter cursor for a vehicle or aircraft now also appears over a service depot that is serving another object. A vehicle waits where it is and an aircraft flies over and waits, and each docks when the depot is free.
