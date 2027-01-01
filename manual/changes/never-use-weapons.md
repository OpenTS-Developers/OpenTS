---
title: Allow weapons to never fire and only provide a guard range
category: feature
release: 0.3.0
targets:
- type: key
  id: NeverUse
  effect: added
credit:
- ZivDero
---

A weapon with [`NeverUse=yes`](/keys/neveruse/) is never fired by the unit or building that has it, and doesn't make it attack anything. If the unit has no `GuardRange`, the `Range` of the weapon still counts for how far away a unit on `Area Guard` or patrol looks for targets.

The weapon still works where it isn't fired as `Primary` or `Secondary`: as an [`AirburstWeapon`](/keys/airburstweapon/), in a missile superweapon or in a trigger action.
