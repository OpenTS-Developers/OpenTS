---
title: Fix arcing shots going into the ground at the maximum distance
category: fix
release: 0.3.0
targets:
- type: key
  id: Arcing
  effect: changed
credit:
- EJ
---

A weapon whose projectile has [`Arcing=yes`](/keys/arcing/) could fire downwards if the target was exactly as far away as it can shoot. This could be different on each computer, so a multiplayer match could go out of sync. Now the weapon always fires upwards at this distance.
