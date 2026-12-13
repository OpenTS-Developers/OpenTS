---
key: WalkFrames
scope: unittype-2
label: Voxel vehicles
when_omitted:
  kind: value
  value: "0"
---

For a `Voxel=yes` vehicle, this count assigns consecutive HVA frames to its movement sequence. The vehicle loops through that range while moving. With no configured range, the vehicle keeps its existing whole-HVA frame cycle. The automatic range starts at frame `0`; [Voxel sequences](/systems/voxel-sequences/) explains range placement and validation.
