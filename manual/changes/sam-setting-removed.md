---
title: The SAM setting of buildings is removed
category: feature
release: 0.3.0
breaking: true
targets:
- type: key
  id: SAM
  effect: removed
- type: system
  id: target-selection
  effect: changed
migration:
- Set [`AG=no`](/keys/ag/) on the projectile of each building with `SAM=yes` that should only attack targets in the air.
- If a building with `SAM=yes` should still fire two shots at a time, set [`Burst=2`](/keys/burst/) on its weapon.
credit:
- ZivDero
---

`SAM=yes` made a building attack only aircraft in the air, with both weapons at the same time. It couldn't attack jumpjets, and often didn't fire at an aircraft while a jumpjet was closer.

Without this setting, a building attacks everything that its [projectile](/systems/projectile-flight/#projectile-targets) can be fired at. The original SAM sites already work like this.
