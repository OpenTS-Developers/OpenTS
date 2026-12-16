---
title: Take sinking vehicles out of combat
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

A vehicle sinking through ice could still be chosen as a target, and objects fired at it until it went under. A sinking vehicle now cannot fire, cannot be taken as a target and is not plotted on the radar, for any house.
