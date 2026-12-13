---
key: StartDeathFrame
scope: unittype-2
label: Voxel vehicles
when_omitted:
  kind: computed
  note: The first HVA frame after the walk, standing and firing ranges, or frame 0 if none is configured.
---

For a `Voxel=yes` vehicle, this sets the first HVA frame in its death sequence. It does not change the default wreck lifetime; [`MaxDeathCounter`](/keys/maxdeathcounter/) controls removal. When omitted, the range follows the walk, standing and firing ranges. [Voxel sequences](/systems/voxel-sequences/) explains automatic placement and validation.
