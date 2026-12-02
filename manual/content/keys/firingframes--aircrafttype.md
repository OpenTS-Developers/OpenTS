---
key: FiringFrames
scope: aircrafttype
label: Voxel aircraft
when_omitted:
  kind: value
  value: "0"
---

For a `Voxel=yes` aircraft, this count assigns HVA frames to the firing sequence. A configured [`FiringSyncFrame1`](/keys/firingsyncframe1/) or [`FiringSyncFrame2`](/keys/firingsyncframe2/) can hold the matching primary-burst round until its countdown value; aircraft sync requires a valid firing range. [Voxel sequences](/systems/voxel-sequences/) explains playback and range validation.
