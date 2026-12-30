---
key: NodeCount
summary: Number of lines in the base plan of a house.
section: ai-base-building#base-plans-in-maps
when_omitted:
  kind: value
  value: "0"
---

:::danger
If `NodeCount` exceeds the number of lines, or if a line has no cell, the game crashes when it loads the map.
:::

If the number is too low, the last lines are ignored.

A misspelled building becomes a base defense that the AI chooses, as with `-1`.
