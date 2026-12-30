---
title: Fix a crash when an animation damages its own building
category: fix
release: 0.2.0
targets:
- type: key
  id: Damage
  scope: animtype
  effect: changed
- type: system
  id: building-animations
  effect: changed
credit: [ZivDero, Rampastring]
---

The game crashed when an animation with [`Damage`](/keys/damage/#scope-animtype) moved its own building across [`ConditionYellow`](/keys/conditionyellow/), and the building then had to replace this animation with its other version. This could happen, for example, with an animation for the damaged building that was still playing after a repair and then damaged the building below `ConditionYellow` again.

Rampastring is credited for the workaround for this crash in ts-patches.
