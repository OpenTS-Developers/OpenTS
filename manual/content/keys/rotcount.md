---
key: RotCount
summary: Does nothing. Facings sets the number of directions of an SHP vehicle.
no_effect: true
see_also: ["Facings"]
when_omitted:
  kind: context-dependent
  note: An AircraftType or UnitType section starts at 32 and an InfantryType section at 8. A BuildingType section is set to 32 when Turret=yes and to 1 otherwise, replacing whatever this key stored.
---

Use [`Facings`](/keys/facings/) instead.
