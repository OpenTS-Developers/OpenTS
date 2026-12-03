---
title: Auto-target neutrals on AttackNeutralUnits
category: feature
release: 0.2.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
breaking: false
credit:
- ZivDero
- dkeeton
---

Outside a campaign, units choosing their own targets skip every object of a neutral house. `AttackNeutralUnits=Yes` in the `[Settings]` section of the client launch file, `SPAWN.INI`, now lets units of every house choose a neutral object whose primary weapon has a range above zero. Unarmed neutral objects, such as civilian buildings, are still skipped, and so is one whose weapon has no range, such as a weapon given only so that `Explodes=yes` has a warhead.

dkeeton is credited for the ts-patches patch this follows.
