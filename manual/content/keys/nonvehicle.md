---
key: NonVehicle
summary: Protects a vehicle from vehicle thieves, but also stops repair weapons from repairing it.
section: capture#vehicle-thieves
see_also: ["SmallVisceroid", "LargeVisceroid", "Jellyfish"]
when_omitted:
  kind: value
  value: "no"
---

Units that repair with a weapon, such as mobile repair vehicles, can't repair a vehicle with `NonVehicle=yes`. A service depot still can.

[`SmallVisceroid=yes`](/keys/smallvisceroid/#scope-unittype) and [`LargeVisceroid=yes`](/keys/largevisceroid/#scope-unittype) always turn it on, even if the section says `NonVehicle=no`.
