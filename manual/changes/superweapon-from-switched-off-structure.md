---
title: Fix superweapons charging when their building is switched off from the start
category: fix
release: 0.2.0
targets:
- type: system
  id: superweapons
  effect: changed
credit: [ZivDero, Rampastring]
---

If a player got a superweapon from a building that was switched off, such as one that is placed like this on a map, the superweapon started to charge anyway. Now it is [on hold](/systems/superweapons/#buildings-with-superweapons) as long as no building that gives it is switched on.

Rampastring is credited for the fix in Vinifera, which this one is based on.
