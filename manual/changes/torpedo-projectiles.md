---
title: Add torpedoes that stay on water
category: feature
release: 0.3.0
targets:
- type: key
  id: Torpedo
  effect: added
- type: system
  id: projectile-flight
  effect: changed
- type: system
  id: target-selection
  effect: changed
credit: [mvdhout1992, Rampastring]
---

`Torpedo=yes` on a projectile in `rules.ini` lets its weapon fire only at targets on water. The projectile explodes when it leaves water, or when it enters a cell that holds its target or an object that is not friendly.

Rampastring is credited for the Vinifera feature this follows.
