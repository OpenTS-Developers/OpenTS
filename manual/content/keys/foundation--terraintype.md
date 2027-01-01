---
key: Foundation
scope: terraintype
label: Terrain objects
summary: The size of the terrain object on the map, in cells.
section: terrain#blocked-cells
when_omitted:
  kind: value
  value: "1x1"
---

:::danger
Only use `1x1`, `2x1`, `1x2`, `2x2`, `2x3`, `3x2`, `3x3` or `3x5`. The sizes that only [buildings](/reference/enums/building-foundation/) can have can freeze the game.
:::
