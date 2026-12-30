---
key: Naval
scope: buildingtype
label: Buildings
summary: The vehicle factory builds naval vehicles instead of all others.
section: locomotors#naval-yards
see_also: ["Factory", "FactoryCategories", "ProductionCategory"]
when_omitted:
  kind: value
  value: "no"
---

It only works with [`Factory=UnitType`](/keys/factory/). If the building also has [`FactoryCategories`](/keys/factorycategories/), these determine what it builds.

`Naval` doesn't put the building on water. That needs [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype).
