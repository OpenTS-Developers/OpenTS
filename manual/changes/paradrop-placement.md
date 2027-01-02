---
title: Fix units dropped by parachute landing under bridges and vehicles off-center
category: fix
release: 0.3.0
targets:
- type: system
  id: transports
  effect: changed
- type: system
  id: terrain
  effect: changed
credit:
- ZivDero
---

Units that an [aircraft drops by parachute](/systems/transports/#parachutes) over a bridge now land on it. Vehicles land in the center of a cell, and nobody jumps outside the map anymore.

If the bridge collapses while a unit is still in the air, the unit now lands on the terrain below it instead of dying. It still dies if it can't enter that terrain, such as a tank above water.

Landing on bridges and in the center of a cell is based on ZivDero's version for Vinifera.
