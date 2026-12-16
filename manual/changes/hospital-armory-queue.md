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
- type: key
  id: RepairBay
  effect: changed
- type: key
  id: Helipad
  effect: changed
- type: command
  id: StopObject
  effect: changed
credit:
- JoyfulShush
---

An infantryman sent into a hospital or armory that is already serving someone now walks there and waits beside it, and enters when the building is free. Before, the cursor refused while the building served someone, so a second infantryman could not be sent in.

An infantryman that still has an order to enter when the building's visits are spent or the building is switched off is refused. It heads for the building's rally point when the building has one; without one it stops trying to enter.

The enter cursor for a vehicle or aircraft now also appears over a service depot that is serving another object. A vehicle waits where it is and an aircraft flies over and waits, and each docks when the depot is free.

A vehicle on the Repair mission and a damaged computer aircraft can now choose a depot that is serving another object. They wait for it instead of looking for a farther free depot.

The enter cursor for an aircraft now also appears over a helipad that is serving another aircraft. The aircraft looks for another free pad of a type its `Dock=` lists, or lands at a clear landing spot when there is none.

Stop now also cancels a wait to enter a hospital, armory or service depot.
