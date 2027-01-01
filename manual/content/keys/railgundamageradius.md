---
key: RailgunDamageRadius
summary: How close to a railgun beam units have to be to take damage. Applies to all railguns.
section: firing-geometry#railguns
see_also: ["IsRailgun", "AmbientDamage", "CollapseChance"]
when_omitted:
  kind: value
  value: "128"
---

A cell is 256 leptons wide. The distance is measured from the beam to the center of a unit. Buildings are hit if the beam crosses one of their cells. With `0`, only the target is hit, whether it is a unit or a building.

Values above 256 have hardly any effect, because the beam only hits units in the cells that it crosses. Units in the cell where it starts aren't hit, unless one is the target.
