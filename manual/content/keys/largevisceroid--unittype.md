---
key: LargeVisceroid
scope: unittype
label: Vehicles
summary: Makes this vehicle a large visceroid, which wanders around by itself and looks for Tiberium when its health is low.
section: tiberium#visceroids
see_also: ["SmallVisceroid", "AltImage", "NonVehicle"]
when_omitted:
  kind: value
  value: "no"
---

It is immune to EMPs and doesn't have to turn toward its target before it fires. Repair weapons can't repair it, and vehicle thieves can't steal it, because it always has [`NonVehicle=yes`](/keys/nonvehicle/).

It needs [special artwork](/systems/tiberium/#visceroid-artwork).
