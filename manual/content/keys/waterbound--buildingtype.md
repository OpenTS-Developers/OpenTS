---
key: WaterBound
scope: buildingtype
label: Buildings
summary: The building is placed on water instead of land.
section: base-adjacency#ground
see_also: [Buildable, PlaceAnywhere]
when_omitted:
  kind: value
  value: "no"
---

The whole foundation has to be on water, not partly on the shore. The building also has to be in the [build area](/systems/base-adjacency/#build-area), so players normally need another building near the shore. A higher [`Adjacent`](/keys/adjacent/) on the building with `WaterBound=yes` makes this easier.

For a naval yard, also set [`Factory=UnitType`](/keys/factory/) and [`Naval=yes`](/keys/naval/#scope-buildingtype).
