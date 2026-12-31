---
title: Fix aircraft not getting the enter cursor over some service depots
category: fix
release: 0.1.0
targets:
- type: system
  id: repair
  effect: changed
- type: key
  id: UnitRepair
  effect: changed
- type: key
  id: RepairBay
  effect: changed
credit: [ZivDero, Iran]
---

When the player selects an aircraft, the enter cursor now appears over every building with [`UnitRepair=yes`](/keys/unitrepair/) that the aircraft can currently use, just as it does over helipads. Before, the building had to be the one in [`RepairBay`](/keys/repairbay/), and an allied one could show the move cursor instead.

Aircraft of the AI and vehicles on the `Repair` mission still only look for the building in `RepairBay`.
