---
title: Launch straight shots level
category: fix
release: 0.3.0
targets:
- type: system
  id: projectile-flight
  effect: changed
credit:
- ZivDero
---

A projectile that is neither [`Arcing=yes`](/keys/arcing/) nor [`Voxel=yes`](/keys/voxel/) now leaves level when its aim point is within 200 leptons of the weapon's height. It used to leave about 1.4 degrees up. Builds on either side of this change compute different flights and desynchronize in a network game or replay.
