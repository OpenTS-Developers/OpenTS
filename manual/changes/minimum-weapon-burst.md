---
title: Fix crashes with weapons that have a Burst of 0
category: fix
release: 0.1.0
targets:
- type: key
  id: Burst
  effect: changed
credit: [ZivDero, dkeeton]
---

A [`Burst`](/keys/burst/) of `0` or a negative number is now treated as `1`. Before, the game divided by this value when the weapon fired, so `0` could crash it.
