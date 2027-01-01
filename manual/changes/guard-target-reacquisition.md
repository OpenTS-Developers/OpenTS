---
title: Fix units on guard not choosing a new target when the old one is out of range
category: fix
release: 0.1.0
targets:
- type: system
  id: target-selection
  effect: changed
credit: [ZivDero, dkeeton, Rampastring]
---

Infantry, vehicles and the player's aircraft on the [`Guard`](/systems/target-selection/#guarding) mission now abandon a target that is out of range, and can choose another.

Engineers still don't look for targets on `Guard`, and aircraft of the AI don't abandon the one that they have.
