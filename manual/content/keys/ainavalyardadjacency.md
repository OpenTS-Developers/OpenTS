---
key: AINavalYardAdjacency
summary: How far from its other buildings the AI can build a naval yard, in cells.
section: ai-base-building#naval-yards
see_also: ["AINavalYardMinimumWater", "AIBaseSpacing", "WaterBound"]
when_omitted:
  kind: value
  value: "20"
---

The distance is measured in a straight line from the middle of the other building to the top cell of the naval yard. If the water is farther away, the AI builds no naval yard.

For players, [`Adjacent`](/keys/adjacent/) sets the distance.
