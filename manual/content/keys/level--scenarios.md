---
key: Level
scope: scenarios
label: Map height
summary: "Height level of all cells that the terrain data of the map doesn't contain."
when_omitted:
  kind: value
  value: "0"
---

It has no effect on the other cells, so you can't raise a whole map with it: their height is in the [terrain data](/formats/scenario-terrain/).

[`Level` in `[Lighting]`](/keys/level/#scope-scenarios-2) is something else: how much brighter high ground is.
