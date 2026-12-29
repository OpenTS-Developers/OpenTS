---
key: SmallVisceroid
scope: unittype
label: Vehicles
summary: Makes this vehicle a small visceroid, which wanders around by itself and merges with another one into a large visceroid.
section: tiberium#visceroids
see_also: ["LargeVisceroid", "AltImage", "NonVehicle"]
when_omitted:
  kind: value
  value: "no"
---

It is immune to EMPs and doesn't have to turn toward its target before it fires. It always has [`NonVehicle=yes`](/keys/nonvehicle/), so it can't be repaired by repair weapons or stolen by vehicle thieves.

Its [artwork](/systems/tiberium/#visceroid-artwork) has a different layout from that of other vehicles.

Any two vehicles with `SmallVisceroid=yes` can merge, even if they belong to different players. The large visceroid then belongs to the owner of the vehicle that stood still.
