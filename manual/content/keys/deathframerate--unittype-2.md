---
key: DeathFrameRate
scope: unittype-2
label: Voxel vehicles
when_omitted:
  kind: value
  value: "1"
---

For a `Voxel=yes` vehicle, this sets how many game frames each death-sequence frame is held. Higher values play the sequence more slowly; values below `1` are treated as `1`. Unlike the shape-drawn scope, the voxel sequence uses the integer value without signed-byte wrapping. [Voxel sequences](/systems/voxel-sequences/) explains the death sequence.
