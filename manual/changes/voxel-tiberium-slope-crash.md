---
title: Fix a crash when debris or a meteor plants Tiberium on a slope
category: fix
release: 0.2.0
targets:
- type: key
  id: IsTiberium
  scope: voxelanimtype
  effect: changed
credit:
- eliasylanen
---

The game could crash when voxel debris with [`IsTiberium=yes`](/keys/istiberium/#scope-voxelanimtype) or a meteor planted Tiberium on a slope. The cell now gets Tiberium that fits the slope, as when Tiberium spreads there.
