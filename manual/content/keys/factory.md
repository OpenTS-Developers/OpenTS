---
key: Factory
summary: What the building produces, such as vehicles or infantry.
section: production#new-factories
when_omitted:
  kind: value
  value: "none"
---

Set `UnitType` for vehicles, `InfantryType` for infantry, `AircraftType` for aircraft or `BuildingType` for buildings. A building can only have one of them. `none` removes the setting in a map or a later file.

Don't use the short names `Unit`, `Infantry`, `Aircraft` and `Building`. The game accepts them, but players can't build anything there.
