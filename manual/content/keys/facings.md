---
key: Facings
summary: The number of directions that an SHP vehicle is drawn in.
section: unit-artwork#shp-vehicles
see_also: ["WalkFrames", "StandingFrames", "FiringFrames", "TurretFacings", "RotCount", "Voxel"]
when_omitted:
  kind: computed
  note: "`8`, or `1` for a vehicle that has neither `Turret=yes` nor `FiringFrames`."
---

With the default of `1`, the vehicle always shows the same side, even while it turns. The same happens with any number other than `8`, `16`, `32` or `64`.
