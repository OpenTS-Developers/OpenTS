---
key: WaterAmount
summary: How much water a random map can have, from 0 to 100.
section: map-generation#water-trees-and-towns
see_also: [Biome, Accessibility]
when_omitted:
  kind: value
  value: "0"
  note: No water.
---

Up to `20`, there are only lakes. Above that, there can also be a river, except in the desert. Higher values also make rivers wider.

The value isn't the part of the map that is under water. Even with `100`, most of the map is normally land. A low value such as `1` can still give a small lake.
