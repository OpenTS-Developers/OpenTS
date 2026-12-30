---
key: Vegetation
summary: How many woods and patches of grass a random map has, from 0 to 100.
section: map-generation#water-trees-and-towns
see_also: [Biome, UrbanPresence]
when_omitted:
  kind: value
  value: "0"
  note: No woods and no grass.
---

It changes the number of woods, not their size. With `50`, there are about half as many as with `100`.

Only temperate and mutated maps have grass. Sand, rocks and rough ground don't depend on this setting, and neither do Tiberium trees and the plants on blue mold and crystals.
