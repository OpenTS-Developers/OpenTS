---
title: Add water and empty-spawner models for voxel vehicles
category: feature
release: 0.3.0
targets:
- type: key
  id: WaterAlt
  effect: added
- type: key
  id: NoSpawnAlt
  effect: added
- type: format
  id: vxl-hva
  effect: changed
credit: [mvdhout1992, ZivDero]
---

A voxel vehicle type can now name other body models in `rules.ini`, with or without a turret. `WaterAlt=yes` draws the vehicle with its `<Image ID>W` model on water, and is on by default for `APC`. `NoSpawnAlt=yes` draws an aircraft spawner with its `<Image ID>WO` model while none of its aircraft are aboard.

A vehicle whose voxel turret, barrel or water model is missing or broken is now drawn without that model. Before, such a file could remove the vehicle's body or crash the game.

ZivDero is credited for the Vinifera implementation this follows.
