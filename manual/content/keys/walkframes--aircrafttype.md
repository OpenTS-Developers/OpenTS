---
key: WalkFrames
scope: aircrafttype
label: Voxel aircraft
when_omitted:
  kind: value
  value: "0"
---

For a `Voxel=yes` aircraft, this count assigns consecutive HVA frames to its movement sequence. The aircraft uses that range while airborne or moving. Without a configured range, the body uses HVA frame `0`. The automatic range starts at frame `0`; [Voxel sequences](/systems/voxel-sequences/) explains range placement and validation.
