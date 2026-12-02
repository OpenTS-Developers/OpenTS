---
key: StartDeathFrame
scope: aircrafttype
label: Voxel aircraft
when_omitted:
  kind: computed
  note: The first HVA frame after the walk, standing and firing ranges, or frame 0 if none is configured.
---

For a `Voxel=yes` aircraft, this sets the first HVA frame in its death sequence. When omitted, the range follows the walk, standing and firing ranges. [Voxel sequences](/systems/voxel-sequences/) explains automatic placement and validation.
