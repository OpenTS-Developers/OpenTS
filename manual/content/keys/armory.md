---
key: Armory
summary: Makes a building an armory, which promotes infantry.
section: repair#armories
when_omitted:
  kind: value
  value: "no"
---

Don't set [`Hospital=yes`](/keys/hospital/), [`UnitRepair=yes`](/keys/unitrepair/) or [`ConstructionYard=yes`](/keys/constructionyard/) on the same building, or it doesn't promote anyone.

Players can't send medics or other infantry with a healing weapon into an armory. They can send engineers only if the armory has [`Repairable=no`](/keys/repairable/).
