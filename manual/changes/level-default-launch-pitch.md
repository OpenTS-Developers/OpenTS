---
title: Fix projectiles starting slightly upward at targets at the same height
category: fix
release: 0.3.0
targets:
- type: system
  id: projectile-flight
  effect: changed
credit:
- ZivDero
---

From version 0.1.0 on, a projectile with neither [`Arcing=yes`](/keys/arcing/) nor [`Voxel=yes`](/keys/voxel/) started about 1.4 degrees too high if the point it was aimed at was at most 200 leptons above or below the weapon. Now it starts level, as in Tiberian Sun.
