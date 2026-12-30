---
key: TiberiumLayout
summary: How many Tiberium fields a random map has outside the start positions, as a value from 0 to 100.
section: map-generation#tiberium-and-veinholes
see_also: [Tiberium, TiberiumWildlife, UseBlueTiberium, NumPlayers]
when_omitted:
  kind: value
  value: "0"
  note: Three fields.
---

There are three fields, plus one for every full 10 points: `0` gives 3, `55` gives 8 and `100` gives 13. The number of players doesn't change this.
