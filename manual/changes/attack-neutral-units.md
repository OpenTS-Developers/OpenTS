---
title: Add a spawn.ini option that lets units attack armed neutral units and buildings automatically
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

In skirmish and multiplayer, units don't [choose neutral units and buildings](/systems/target-selection/#choosing-a-target) as targets by themselves. With `AttackNeutralUnits=Yes` in the `[Settings]` section of [`spawn.ini`](/formats/spawn-ini/), the units of all players now attack those that have a primary weapon with a range above `0`.

Unarmed ones, such as civilian buildings, are still ignored. So are those with a weapon without a range, such as one that is only there for the explosion with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype).

dkeeton is credited for the ts-patches patch this follows.
