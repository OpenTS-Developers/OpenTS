---
key: StartStandFrame
scope: aircrafttype
label: Voxel aircraft
when_omitted:
  kind: computed
  note: The first HVA frame after the walk range, or frame 0 if no walk range is configured.
---

For a `Voxel=yes` aircraft, this sets the first HVA frame in its landed, stationary sequence. When omitted, the range follows the walk range. [Voxel sequences](/systems/voxel-sequences/) explains automatic placement and validation.
