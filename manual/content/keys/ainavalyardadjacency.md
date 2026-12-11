---
key: AINavalYardAdjacency
summary: How many cells from one of its structures a computer house looks for a site for a water-bound structure.
see_also: ["AINavalYardMinimumWater", "AIBaseSpacing", "WaterBound", "system:ai-base-building"]
when_omitted:
  kind: value
  value: "20"
---

```ini title="rules.ini"
[AI]
AINavalYardAdjacency=12 ; keep shipyards close to the base
```

When a computer house searches for a site for a [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype) structure, such as a shipyard, it tries only sites whose north-west foundation corner lies within this many cells of the center cell of a structure it owns. A lower value keeps such structures close to the base, and a base far from water then builds none. [Water-bound structures](/systems/ai-base-building/#water-bound-structures) describes the rest of the search.

The distance is the straight-line distance between the two cells, rounded down to whole cells. The key does not affect a player's house.
