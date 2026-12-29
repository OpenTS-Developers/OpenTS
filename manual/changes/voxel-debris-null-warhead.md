---
title: Fix errors when debris without a warhead bounces
category: fix
release: 0.1.0
targets:
- type: key
  id: Warhead
  scope: voxelanimtype
  effect: changed
credit:
- ZivDero
- AlexB
---

If voxel debris has no [`Warhead`](/keys/warhead/#scope-voxelanimtype), its bounces now do no damage, but still play their animation and sound. Before, the game tried to do damage without a warhead, and this set the `Damage` of this type of debris to `0`.
