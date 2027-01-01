---
key: Jellyfish
summary: Makes a vehicle damage enemies next to it, instead of firing its weapon.
section: locomotors#jellyfish
see_also: ["Primary", "IsLimpetDrone", "NonVehicle"]
when_omitted:
  kind: value
  value: "no"
---

Use an SHP, because a voxel doesn't show the attack. The SHP has no facings: frames `0` to `15` play while the vehicle moves or stands still, and `16` to `32` after it has hit something.

The [`Verses`](/keys/verses/) of the warhead apply twice, so `50%` leaves only a quarter of the damage. A building takes the damage once for each of its cells next to the vehicle.

Without a [`Report`](/keys/report/#scope-weapontype) on the weapon, each hit plays the first sound of `[SoundList]`.

Vehicles with the levitate locomotor fly to their targets. With any other [`Locomotor`](/keys/locomotor/), the vehicle doesn't approach a target by itself, so it has to be moved next to it.
