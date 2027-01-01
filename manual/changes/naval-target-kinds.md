---
title: Add submarines, torpedoes, and projectiles for targets on or under water
category: feature
release: 0.3.0
targets:
- type: key
  id: AN
  effect: added
- type: key
  id: AS
  effect: added
- type: key
  id: Underwater
  effect: added
- type: key
  id: Level
  scope: bullettype
  effect: added
- type: system
  id: target-selection
  effect: changed
credit:
- ZivDero
---

Projectiles have two new settings next to `AA` and `AG`: [`AN`](/keys/an/) sets whether they can be fired at targets on water and beaches, and [`AS=yes`](/keys/as/) allows them to hit submerged targets. Without `AN`, the value of `AG` is used.

A unit or building with [`Underwater=yes`](/keys/underwater/) is [submerged](/systems/cloaking/#submarines) from the moment it starts to cloak until it has fully uncloaked, unless it is in the air. Projectiles that are already in flight lose it when it starts or finishes cloaking, except those with `AS=yes`. Vehicles with `Underwater=yes` leave no wake, and explode instead of sinking unless they have `Sinks=yes`.

[`Level=yes`](/keys/level/#scope-bullettype) makes a projectile a torpedo. A homing torpedo doesn't turn up or down. Torpedoes explode as soon as they are over a cell that isn't `Water` or `Beach`.
