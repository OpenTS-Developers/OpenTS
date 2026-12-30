---
key: NumPlayers
summary: The number of players that a random map is made for, from 2 to 8. More players get a larger map.
section: map-generation#map-size
see_also: [Width, Height, Seed, TiberiumLayout, Tiberium]
when_omitted:
  kind: context-dependent
  note: The map generator uses 2. A map file with RandomMap=yes can't be started from the skirmish menu or a multiplayer lobby without it.
---

A skirmish with more players than this number can't be started. The multiplayer lobby only counts human players, so with AI players there can be too few start positions. The players without a start position then start at a random place.

With more players, there is also more Tiberium. Each player has a field, and the other fields are normally larger.
