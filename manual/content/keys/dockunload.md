---
key: DockUnload
summary: Lets harvesters unload their Tiberium at the building.
section: harvesting#refineries
see_also: ["Dock", "Refinery"]
when_omitted:
  kind: value
  value: "no"
---

Harvesters never unload at a building that also has [`UnitRepair=yes`](/keys/unitrepair/), [`UnitReload=yes`](/keys/unitreload/), [`Helipad=yes`](/keys/helipad/), [`Hospital=yes`](/keys/hospital/) or [`Armory=yes`](/keys/armory/).

Vein harvesters need a building with [`Weeder=yes`](/keys/weeder/#scope-buildingtype) instead of `DockUnload=yes`.
