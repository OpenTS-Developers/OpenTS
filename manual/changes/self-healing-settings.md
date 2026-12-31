---
title: Add settings for the amount, speed and limit of self-healing
category: feature
release: 0.2.0
targets:
- type: key
  id: SelfHealStep
  effect: added
- type: key
  id: SelfHealRate
  effect: added
- type: key
  id: SelfHealCap
  effect: added
- type: key
  id: SelfHealingStep
  effect: added
- type: key
  id: SelfHealingRate
  effect: added
- type: key
  id: SelfHealingCap
  effect: added
- type: system
  id: repair
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, JoyfulShush, Rampastring]
---

[`SelfHealStep`](/keys/selfhealstep/), [`SelfHealRate`](/keys/selfhealrate/) and [`SelfHealCap`](/keys/selfhealcap/) in `[General]` set how much health a unit or building restores in each step, the time between two steps in minutes, and the part of its health at which it stops, such as `.5`. [`SelfHealingStep`](/keys/selfhealingstep/), [`SelfHealingRate`](/keys/selfhealingrate/) and [`SelfHealingCap`](/keys/selfhealingcap/) do the same for a single type.

Without these settings, everything heals as before: 1 health at a time, with [`RepairRate`](/keys/repairrate/) as the time between two steps, up to [`ConditionYellow`](/keys/conditionyellow/). A step of `0` works like `1`, so it doesn't turn self-healing off.

If the time between two steps is shorter than a frame, the unit or building now heals in every frame. This used to crash the game.
