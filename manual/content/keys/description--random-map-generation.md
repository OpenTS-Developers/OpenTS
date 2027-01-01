---
key: Description
scope: random-map-generation
label: Random maps
summary: The name of the saved random map in the list for loading, saving and deleting.
section: map-generation#seed-files
see_also: [Seed, NumPlayers]
when_omitted:
  kind: context-dependent
  note: The map has no name in these lists, but it can still be loaded.
---

The name can have up to 127 characters, but the lobby only shows the first 43. **Save Map** writes the name that the player enters.

After loading the map, the host also sees this name in the lobby. The other players see the general name for random maps.
