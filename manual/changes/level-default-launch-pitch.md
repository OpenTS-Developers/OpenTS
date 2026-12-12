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

A projectile that is neither [`Arcing=yes`](/keys/arcing/) nor [`Voxel=yes`](/keys/voxel/) now leaves level when its aim point is within 200 leptons of the weapon's height, the way Tiberian Sun launches it. Since 0.1.0, a mistake in the reconstructed source launched it about 1.4 degrees up, and this fix corrects it. Builds on either side of this change compute different flights and desynchronize in a network game or replay.
