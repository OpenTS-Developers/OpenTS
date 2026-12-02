---
key: DeathFrames
scope: unittype-2
label: Voxel vehicles
when_omitted:
  kind: value
  value: "0"
---

For a `Voxel=yes` vehicle, this count assigns HVA frames to its death sequence and, from `1` through `127`, enables the vehicle's wreck behavior. The sequence holds its last frame; [`MaxDeathCounter`](/keys/maxdeathcounter/) controls when the wreck is removed. Values above `127` wrap in the vehicle's signed-byte wreck field and can disable the wreck. [Voxel sequences](/systems/voxel-sequences/) explains range placement and validation.
