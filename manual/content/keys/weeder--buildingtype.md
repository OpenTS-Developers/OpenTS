---
key: Weeder
scope: buildingtype
label: Buildings
summary: Lets vein harvesters unload at the building.
section: veins#unloading
when_omitted:
  kind: value
  value: "no"
---

The building doesn't need [`DockUnload`](/keys/dockunload/), [`Refinery`](/keys/refinery/) or [`Storage`](/keys/storage/).

It never plays its [`PreProductionAnim`](/keys/preproductionanim/) for vein harvesters. To play its [`ProductionAnim`](/keys/productionanim/) when a harvester is empty, set `Refinery=yes`.
