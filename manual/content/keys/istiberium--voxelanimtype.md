---
key: IsTiberium
scope: voxelanimtype
label: Voxel animations
summary: Plants Tiberium where this debris comes down, or around that spot if it is a meteor.
section: debris#tiberium
see_also: ["system:tiberium", "IsMeteor", "Spawns"]
when_omitted:
  kind: value
  value: "no"
---

If its [`Duration`](/keys/duration/) is over while it is still higher than a bridge, it plants no Tiberium.

Pieces that don't come from a destroyed unit or building, such as pieces of a meteor, get the color of Tiberium.
