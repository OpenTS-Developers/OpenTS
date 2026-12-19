---
title: Choose which projectiles hit targets on water and under it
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

A projectile section in `rules.ini` can now set `AN=` and `AS=` beside `AA=` and `AG=`. `AN=` decides whether a weapon firing it may hit objects and map cells on water and beaches, and takes the `AG=` value when omitted. `AS=yes` lets it hit submerged objects.

An infantry, vehicle, aircraft or structure type with `Underwater=yes` is submerged whenever it is not in the air and not fully uncloaked, so only `AS=yes` weapons may hit it then. An `AS=yes` projectile already in flight keeps such an object as its target when it starts or finishes cloaking; other projectiles lose it. A vehicle of such a type lays no wake, and it explodes instead of sinking when destroyed unless its type sets `Sinks=yes`.

`Level=yes` on a projectile makes it travel like a torpedo: a homing projectile keeps the pitch it was launched with, and any projectile explodes as soon as it is over a cell whose land type is neither `Water` nor `Beach`.
