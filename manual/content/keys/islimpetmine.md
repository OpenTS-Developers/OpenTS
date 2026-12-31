---
key: IsLimpetMine
summary: Makes the building a limpet mine that vehicles can drive over.
section: deploying#limpet-drones
see_also: [DeploysInto, UndeploysInto, EMPulseCannon, ImmuneToEMP, IsMobileWar, "system:emp-pulse"]
when_omitted:
  kind: value
  value: "no"
---

Infantry can only walk over the mine if the mine has [`InvisibleInGame=yes`](/keys/invisibleingame/).

Players can't order it to attack. It normally only fires at targets that it finds itself, so don't set [`NoAutoFire=yes`](/keys/noautofire/) on it.

An EMP destroys the mine, unless it has [`ImmuneToEMP=yes`](/keys/immunetoemp/) or `InvisibleInGame=yes`.
