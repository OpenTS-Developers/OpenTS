---
key: Hospital
summary: Makes a building a hospital, which heals infantry for free.
section: repair#hospitals
when_omitted:
  kind: value
  value: "no"
---

Players can't send medics and other infantry with a healing weapon into a hospital. Give them [`SelfHealing=yes`](/keys/selfhealing/) instead. Engineers can only be sent in if the hospital has [`Repairable=no`](/keys/repairable/). Otherwise they repair the building.

Don't set [`UnitRepair=yes`](/keys/unitrepair/) or [`ConstructionYard=yes`](/keys/constructionyard/) on the same building, or it doesn't heal anyone.
