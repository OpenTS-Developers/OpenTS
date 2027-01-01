---
title: Fix crashes with ShakeScreen values from -1 to 1
category: fix
release: 0.2.0
targets:
- type: key
  id: ShakeScreen
  effect: changed
credit: [ZivDero, CCHyper]
---

With [`ShakeScreen=0`](/keys/shakescreen/), the game crashed when a building was destroyed. With values from `-1` to `1`, it crashed when a vehicle with an explosion animation was destroyed.

CCHyper is credited for the Vinifera fix that this follows.
