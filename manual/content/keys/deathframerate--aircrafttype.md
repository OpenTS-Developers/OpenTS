---
key: DeathFrameRate
scope: aircrafttype
label: Voxel aircraft
when_omitted:
  kind: value
  value: "1"
---

For a `Voxel=yes` aircraft, this sets how many game frames each death-sequence frame is held. Higher values play the sequence more slowly; values below `1` are treated as `1`. [Voxel sequences](/systems/voxel-sequences/) explains the death sequence.
