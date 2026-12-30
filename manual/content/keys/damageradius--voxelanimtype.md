---
key: DamageRadius
scope: voxelanimtype
label: Voxel animations
summary: Units and buildings in the cell where it bounces take damage up to this distance, in leptons. Doesn't change the final explosion.
section: debris#landing
see_also: ["Damage", "Warhead", "BounceAnim", "MinDamage"]
when_omitted:
  kind: value
  value: "0"
---

`512` is enough for every unit in the cell. The distance isn't a straight line: the differences along the two axes of the map are added up. With `0`, a bounce hardly ever hits anything.

A bounce on a bridge damages the units under the bridge, not those on it.
