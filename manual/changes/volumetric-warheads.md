---
title: Allow explosions on the ground to damage units in the air
category: feature
release: 0.3.0
targets:
- type: key
  id: Volumetric
  effect: added
- type: system
  id: warheads
  effect: changed
credit:
- ZivDero
---

Set [`Volumetric=yes`](/keys/volumetric/) on the warhead. Its [damage radius](/systems/warheads/#explosion-radius) has to be large enough to reach the units.
