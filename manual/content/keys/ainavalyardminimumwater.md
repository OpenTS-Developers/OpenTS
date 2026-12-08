---
key: AINavalYardMinimumWater
summary: How many connected water cells a computer house's site for a water-bound structure must open onto.
see_also: ["AINavalYardAdjacency", "AIBaseSpacing", "WaterBound", "system:ai-base-building"]
when_omitted:
  kind: value
  value: "128"
---

```ini title="rules.ini"
[AI]
AINavalYardMinimumWater=64 ; accept a site on a smaller lake
```

A computer house places a [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype) structure, such as a shipyard, only where at least this many water cells connect to one open side of its site. A lower value lets the house build on a small lake or a narrow channel, and a higher value keeps it to open water. [Water-bound structures](/systems/ai-base-building/#water-bound-structures) describes the rest of the search.

A water cell here is one whose land type has a `Float=` movement cost above zero. Cells connect through all eight neighbors. The count never passes through the structure's own cells or a cell holding another structure, and water reached only from another open side does not add to it. The key does not affect a player's house.
