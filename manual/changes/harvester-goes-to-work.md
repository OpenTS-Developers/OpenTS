---
title: Harvesters now start harvesting when they leave a war factory or service depot
category: feature
release: 0.2.0
targets:
- type: key
  id: Harvester
  scope: unittype
  effect: changed
- type: key
  id: Weeder
  scope: unittype
  effect: changed
- type: system
  id: tiberium
  effect: changed
- type: system
  id: veins
  effect: changed
credit: [ZivDero, AlexB]
---

Harvesters and vein harvesters used to stop on the cell in front of the building. If the war factory has a rally point, they now drive there first and look for Tiberium or veins from there.

Armed harvesters now behave like unarmed ones when they have nothing to do. They used to guard like any other armed vehicle. Those of the AI now go back to harvesting. A player's harvester only does so if it stops on Tiberium, or on veins if it is a vein harvester. Anywhere else, it guards.
