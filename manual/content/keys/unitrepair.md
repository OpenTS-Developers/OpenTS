---
key: UnitRepair
summary: Makes a building a service depot, which repairs vehicles and aircraft.
section: repair#service-depots
when_omitted:
  kind: value
  value: "no"
---

Units are repaired in the middle of the building. So give it a [`Foundation`](/keys/foundation/#scope-buildingtype) with an odd width and height in `art.ini`, such as `3x3`. Otherwise most vehicles stop too far from the middle and are never repaired.

Don't set [`Hospital=yes`](/keys/hospital/), [`Armory=yes`](/keys/armory/) or [`ConstructionYard=yes`](/keys/constructionyard/) on the same building, or it doesn't repair anything.

Aircraft aren't reloaded on a service depot, even with [`UnitReload=yes`](/keys/unitreload/).
