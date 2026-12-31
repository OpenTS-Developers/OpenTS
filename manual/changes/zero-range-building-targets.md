---
title: Units no longer attack buildings with a Range=0 weapon by themselves
category: balance
release: 0.3.0
targets:
- type: key
  id: Range
  scope: weapontype
  effect: changed
- type: system
  id: target-selection
  effect: changed
credit:
- ZivDero
- dkeeton
---

A building whose [`Primary`](/keys/primary/) weapon has [`Range=0`](/keys/range/#scope-weapontype) is no longer [chosen as a target](/systems/target-selection/#choosing-a-target) by the AI, by teams or by the player's vehicles. Players can still order an attack, and [deployed vehicles](/keys/undeploysinto/) are still attacked.

dkeeton is credited for the ts-patches patch this follows.
