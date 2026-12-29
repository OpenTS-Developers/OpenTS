---
key: Tiberium
scope: random-map-generation
label: Random maps
summary: How much Tiberium the map has away from the start positions, from 1 to 100.
section: map-generation#tiberium-and-veinholes
see_also: [TiberiumLayout, TiberiumWildlife, UseBlueTiberium, NumPlayers]
when_omitted:
  kind: value
  value: "0"
  note: Same as `1`.
---

If there is enough room, even `1` gives nearly half as much as `100`, and `0` is the same as `1`. So you can't make a random map without Tiberium.
