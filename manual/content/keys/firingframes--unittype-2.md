---
key: FiringFrames
scope: unittype-2
label: Voxel vehicles
when_omitted:
  kind: value
  value: "0"
---

For a `Voxel=yes` vehicle, this count assigns HVA frames to the firing sequence. The vehicle plays the sequence after a shot; configured [`FiringSyncFrame1`](/keys/firingsyncframe1/) or [`FiringSyncFrame2`](/keys/firingsyncframe2/) can start it before the matching primary-burst round. While moving, the body remains on its walk sequence and the turret and barrel use the firing frame. [Voxel sequences](/systems/voxel-sequences/) explains playback and range validation.

Keep the count between `0` and `127`. The vehicle also stores it in a signed byte and uses that value to time firing playback.
