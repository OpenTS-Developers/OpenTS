---
key: MaxDamage
summary: The most damage that a target can take from one hit.
section: warheads#explosion-damage
see_also: ["MinDamage", "Verses", "AtomDamage"]
when_omitted:
  kind: value
  value: "1000"
---

An explosion can do this much to each target in its radius. With [`BuildingDamagePerCell=yes`](/keys/buildingdamagepercell/), it can do this much for each cell of a building.

[Damage that ignores `Immune`](/keys/immune/#scope-aircrafttype) has no limit.
