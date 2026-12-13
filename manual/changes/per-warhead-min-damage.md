---
title: Let a warhead set its own minimum damage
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

Set `MinDamage` on a warhead type to give close hits their own damage floor. An omitted or negative value uses the global floor from `[CombatDamage]`.

The [low-power damage tick](/systems/power/#the-structure-damage-tick) uses the floor on the warhead named by `C4Warhead`.
