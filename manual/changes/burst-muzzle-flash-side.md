---
title: Fix muzzle flashes and lasers appearing at the wrong barrel
category: fix
release: 0.3.0
targets:
- type: key
  id: Burst
  effect: changed
credit:
- ZivDero
---

If a weapon has a [`Burst`](/keys/burst/) above `1` and its firing position is to the side, the side changes with each shot. The muzzle flash and the laser beam appeared on the other side than the projectile. Now they appear on the same side.
