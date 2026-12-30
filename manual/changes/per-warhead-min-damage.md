---
title: Allow warheads to have their own minimum damage
category: feature
release: 0.3.0
targets:
- type: key
  id: MinDamage
  scope: warheadtype
  effect: added
- type: system
  id: warheads
  effect: changed
- type: system
  id: power
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- JoyfulShush
- ZivDero
---

[`MinDamage`](/keys/mindamage/#scope-warheadtype) on a warhead sets the least damage that it does close to the center of the explosion. Without it, or with a negative number, the value from `[CombatDamage]` is used.

For the damage that buildings take during [low power](/systems/power/#damage), the `MinDamage` of the warhead in `C4Warhead` is used.
