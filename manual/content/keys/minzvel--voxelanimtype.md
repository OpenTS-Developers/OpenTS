---
key: MinZVel
scope: voxelanimtype
label: Voxel animations
summary: "Lowest speed at which debris is thrown up, in leptons per frame. For a meteor, set a negative number: the lower it is, the faster it falls."
section: debris#flight
see_also: ["MaxZVel", "MaxXYVel", "IsMeteor"]
when_omitted:
  kind: value
  value: "3.5"
---

Don't set it higher than [`MaxZVel`](/keys/maxzvel/), or the game can crash.

The slower a meteor falls, the farther it lands from its target.
