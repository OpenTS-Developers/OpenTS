---
key: StartFiringFrame
scope: aircrafttype
label: Voxel aircraft
when_omitted:
  kind: computed
  note: The first HVA frame after the walk and standing ranges, or frame 0 if neither is configured.
---

For a `Voxel=yes` aircraft, this sets the first HVA frame in its firing sequence. When omitted, the range follows the walk and standing ranges. [Voxel sequences](/systems/voxel-sequences/) explains automatic placement and validation.
