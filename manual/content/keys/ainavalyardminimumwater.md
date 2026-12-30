---
key: AINavalYardMinimumWater
summary: How much connected water the AI needs next to a naval yard, in cells.
section: ai-base-building#naval-yards
see_also: ["AINavalYardAdjacency", "AIBaseSpacing", "WaterBound"]
when_omitted:
  kind: value
  value: "128"
---

The AI doesn't check whether ships can get anywhere from there, so set a higher value if it builds naval yards in small lakes. With `0`, any amount is enough, but one side of the naval yard still has to be open to the water.
