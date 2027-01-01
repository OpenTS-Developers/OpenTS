---
title: Prevent flames from accumulating on buildings
category: feature
release: 0.3.0
targets:
- type: key
  id: BuildingFlameSpawnBlockFrames
  effect: added
credit:
- JoyfulShush
- Rampastring
---

Prevents flames from appearing on buildings crossing the half health threshold repeatedly.
A building can now only catch fire once every `BuildingFlameSpawnBlockFrames` frames.

Credits to Rampastring for their original Vinifera implementation.
