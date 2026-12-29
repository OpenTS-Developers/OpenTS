---
key: AIBaseSpacing
summary: Space that the AI leaves on each side of its buildings, in cells.
section: ai-base-building#placement
when_omitted:
  kind: value
  value: "1"
---

With `0`, the AI can place buildings directly next to each other. Don't use negative numbers, or it may not find a place for small buildings.

A higher value also moves the [walls](/systems/ai-base-building/#walls) of the AI farther away from its buildings.
