---
title: Fix debris doing less damage with each hit
category: fix
release: 0.1.0
targets:
- type: key
  id: Damage
  scope: voxelanimtype
  effect: changed
credit:
- ZivDero
- AlexB
---

Each bounce of voxel debris now does the full [`Damage`](/keys/damage/#scope-voxelanimtype) from `rules.ini` to everything that it hits. It is only reduced as usual, for example by armor and distance. Before, each reduced value replaced the `Damage` of this type of debris, so all later bounces and explosions of the same type were weaker too.
