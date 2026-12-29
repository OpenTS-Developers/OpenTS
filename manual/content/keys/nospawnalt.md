---
key: NoSpawnAlt
summary: Draws a voxel aircraft spawner with a separate model while none of its aircraft are aboard.
see_also: ["WaterAlt", "Voxel", "Spawns", "SpawnsNumber", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "no"
---

`NoSpawnAlt=yes` loads a second body model, `<Image ID>WO.VXL` with its `<Image ID>WO.HVA` motion file, and draws the vehicle with it while none of its aircraft are aboard. The vehicle must be an [aircraft spawner](/systems/aircraft-spawners/) drawn from a voxel model, with [`Voxel=yes`](/keys/voxel/) in its art section.

```ini title="rules.ini"
[CARRIER]      ; a UnitType registered in [VehicleTypes]
Image=CARRIER
Spawns=HORNET
SpawnsNumber=3
NoSpawnAlt=yes ; draws CARRIERWO.VXL and CARRIERWO.HVA while all three are away
```

The model appears when the last aircraft aboard launches. The normal model returns as soon as one aircraft docks, even though it still has to rearm, or a replacement for a lost one appears aboard.

Only the body changes. A turret and barrel are drawn on this model as they are on the normal one, and the vehicle keeps the shadow of its normal model. On water, the model from [`WaterAlt=yes`](/keys/wateralt/) is drawn instead of this one.

If either file is missing or cannot be read in full, the vehicle keeps its normal model.
