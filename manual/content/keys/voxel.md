---
key: Voxel
summary: Draws a vehicle, aircraft, or projectile from a voxel model instead of an SHP file.
section: unit-artwork#voxel-models
see_also: ["Image", "ShadowIndex", "Turret", "Theater"]
when_omitted:
  kind: value
  value: "no"
---

Aircraft always need `Voxel=yes`, or they are invisible. Infantry and buildings always use an SHP, but a building can have a voxel turret ([`TurretAnimIsVoxel`](/keys/turretanimisvoxel/)). Don't set `Voxel` on particles, or most of them are invisible.

If the model of a vehicle is missing, the game doesn't use its SHP instead.

:::danger
If one of these files is missing, the game crashes when it draws the projectile or vehicle:

- The `.VXL` or `.HVA` of a projectile with `Voxel=yes`.
- `<Image>BARL.HVA` of an SHP vehicle that has a `<Image>BARL.VXL`.
- `<Image>W.VXL` of the vehicle with the ID `APC`, unless it has a turret. This is its model on water, so add it and `<Image>W.HVA` if you change its `Image`. No other vehicle has a separate model for water.
:::
