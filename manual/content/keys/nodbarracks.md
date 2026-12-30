---
key: NODBarracks
summary: Infantry normally leaves the building at the same place as at the original Hand of Nod.
section: production#infantry
see_also: [GDIBarracks, ExitCoord]
when_omitted:
  kind: value
  value: "no"
---

A barracks also needs `Factory=InfantryType`, and an entry in [`PrerequisiteBarracks`](/keys/prerequisitebarracks/) to count for `BARRACKS`.

With [`GDIBarracks=yes`](/keys/gdibarracks/) on the same building, the cell of `GDIBarracks` is tried first.

It also works for infantry that leaves a building with [`Hospital=yes`](/keys/hospital/) or [`Armory=yes`](/keys/armory/), and for vehicles that leave a service depot without a rally point.
