---
title: Fix attacks on cloaked buildings that are only partly in sensor coverage
category: fix
release: 0.3.0
targets:
- type: system
  id: cloaking
  effect: changed
credit: [ZivDero]
---

A cloaked enemy building can now only be attacked if its center is in the attacker's [sensor coverage](/systems/cloaking/#sensor-coverage). Before, units could also fire at a building larger than one cell if only its top left cell was covered. What the player sees and what units attack by themselves already depended on the center.
