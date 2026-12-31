---
title: Fix units and air defenses ignoring flying vehicles
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
credit:
- ZivDero
---

Infantry, vehicles and buildings with a weapon against targets in the air now attack vehicles with the [jumpjet locomotor](/systems/locomotors/) by themselves. Before, they only chose them as targets on the ground. On `Hunt`, they now also find flying vehicles and jumpjets anywhere on the map, if [`TargetZoneScan`](/keys/targetzonescan/) allows it.
