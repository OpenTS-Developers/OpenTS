---
title: Units wait for a busy hospital, armory or service depot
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

Players can now send infantry to a hospital or armory that is in use. The infantry waits next to the building and enters one by one. If the building is switched off or out of `Ammo` when it is their turn, they go to its rally point, if there is one that they can use.

Vehicles and aircraft can be sent to a busy [service depot](/systems/repair/#service-depots) too, and wait near it. The [Stop Object](/commands/stopobject/) hotkey ends the wait at all three buildings.

Vehicles on the `Repair` mission and damaged aircraft of the AI may now wait for a busy service depot, even if another one farther away is free.

The enter cursor now also appears over a landing pad that is occupied. An aircraft that is sent there looks for a free one from its [`Dock`](/keys/dock/) list, or else for a free place to land.
