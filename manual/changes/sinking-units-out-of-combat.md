---
title: Fix units firing at vehicles that are already sinking
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: system
  id: cloaking
  effect: changed
credit: [ZivDero]
---

Vehicles that sank through ice could still be attacked until they were under water. Now a sinking vehicle can't be chosen as a target, can't fire, and isn't on the radar of any player.
