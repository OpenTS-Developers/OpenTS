---
key: StandingFrames
scope: aircrafttype
label: Voxel aircraft
when_omitted:
  kind: computed
  note: 1 when FiringFrames is above 0 and StandingFrames is omitted, and 0 otherwise.
---

For a `Voxel=yes` aircraft, this count assigns HVA frames to the landed, stationary sequence. When that range is unavailable, the aircraft uses the first walk frame if one is configured, or frame `0`. The automatic range follows the walk range; [Voxel sequences](/systems/voxel-sequences/) explains range placement and validation.
