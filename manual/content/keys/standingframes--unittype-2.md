---
key: StandingFrames
scope: unittype-2
label: Voxel vehicles
when_omitted:
  kind: computed
  note: 1 when FiringFrames is above 0 and StandingFrames is omitted, and 0 otherwise.
---

For a `Voxel=yes` vehicle, this count assigns HVA frames to the stationary sequence. When that range is unavailable, the vehicle uses the first walk frame if one is configured. The automatic range follows the walk range; [Voxel sequences](/systems/voxel-sequences/) explains range placement and validation.
