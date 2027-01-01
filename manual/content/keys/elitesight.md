---
key: EliteSight
summary: How far a unit or building can see once it is elite, in cells.
section: veterancy#sight
see_also: [Sight, VeteranSight]
when_omitted:
  kind: value
  value: "-1"
  note: Elites use [`VeteranSight`](/keys/veteransight/#scope-aircrafttype) if it is above `0`, or else [`Sight`](/keys/sight/).
---

Units and buildings only become elite if [`VeteranCap`](/keys/veterancap/) is `2` or more. The default is `1`.
