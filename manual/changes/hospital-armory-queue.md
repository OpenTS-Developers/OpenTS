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

Players can now send infantry to a busy hospital or armory. They wait beside the building and enter one at a time. If the building is switched off or out of visits when they try to enter, they leave for its rally point if they can use it.

Players can also send vehicles and aircraft to a busy service depot. Vehicles wait in place and aircraft fly to the depot to wait. Stop cancels the wait at a hospital, armory or depot.

Vehicles on the Repair mission and damaged computer-controlled aircraft can now wait for a busy depot even when a more distant depot is free.

A busy helipad now shows the enter cursor. An aircraft sent there looks for a free pad of a type listed in `Dock=`. If it finds none, it looks for a clear landing spot.
