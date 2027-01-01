---
title: Fix flying vehicles and drop pods taking no damage from explosions
category: fix
release: 0.3.0
targets:
- type: system
  id: warheads
  effect: changed
- type: system
  id: drop-pods
  effect: changed
credit:
- ZivDero
---

Vehicles with the [jumpjet locomotor](/systems/locomotors/) took no damage in the air, and neither did infantry in falling [drop pods](/systems/drop-pods/), although enemies fired at the pods. Now explosions damage them like aircraft and jumpjets.

Units in the air are no longer damaged by their own shots.
