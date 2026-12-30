---
key: TurretFacings
summary: The number of directions that the turret of an SHP vehicle is drawn in.
section: unit-artwork#shp-turrets
see_also: ["StartTurretFrame", "Facings", "Turret", "WalkFrames"]
when_omitted:
  kind: value
  value: "32"
---

It can be different from the [`Facings`](/keys/facings/) of the vehicle. With any number other than `8`, `16`, `32` or `64`, the turret always shows its first frame.
